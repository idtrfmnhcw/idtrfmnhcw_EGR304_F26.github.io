/* Team 107 - User Controls & Safety | PIC18F57Q43, XC8, MCC Melody
 * Program 3 Rev B - Short-press Start/Pause, safety and check-off.
 * Replace the existing main.c with ONLY this file. Keep MCC-generated drivers.
 * MCC: HFINTOSC 64 MHz; ADCC basic, software trigger, right aligned, VDD/VSS;
 * DAC1 OUT1 RA2, VDD/VSS; PWM1 slice 1 output 1 on RC4, 4 kHz, 0% at reset;
 * UART1 polling TX RF0, RX RF1, 9600 8N1 (USB CDC); RD0/RD1 initial low, RD2 input.
 * Educational prototype only: not a safety-rated emergency-stop circuit.
 */
#define TEST_MODE 3
#ifndef _XTAL_FREQ
#define _XTAL_FREQ 64000000UL
#endif
#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/dac/dac1.h"
#include "mcc_generated_files/pwm/pwm1_16bit.h"
#include "mcc_generated_files/uart/uart1.h"

/* Measure actual Nano VTG before integration; adjust this value accordingly.
 * 3200 mV leaves a nominal margin below the agreed 3.3 V speed limit.
 * Verify the actual DAC output under load; software is NOT a level shifter.
 */
#define DAC_REF_MV 5000UL
#define SPEED_MAX_MV 3200UL
#define DAC_LIMIT ((uint8_t)((SPEED_MAX_MV * 256UL) / DAC_REF_MV))
#define PRESS_TICKS 8u      /* ~8 ms minimum stable press */
#define RELEASE_TICKS 15u   /* ~15 ms stable release to rearm */
#define SAFE_RELEASE_TICKS 30u
#define LOG_TICKS 300u
#define ADC_TIMEOUT_US 200u

/* Input polarities from the Rev C schematic; LEDs assumed active high. */
#define ESTOP_RAW (PORTBbits.RB0 != 0)
#define START_RAW (PORTBbits.RB1 == 0)
#define DEBUG_RAW (PORTEbits.RE0 == 0)
#define GRIP_CMD_IN (PORTDbits.RD2 != 0)
#define OBJ_IN (PORTDbits.RD3 != 0)
#define POS_IN (PORTDbits.RD4 != 0)
#define SAFE_OUT LATDbits.LATD0
#define RUN_OUT LATDbits.LATD1
#define GREEN_LED LATBbits.LATB2
#define RED_LED LATBbits.LATB3
#define DEBUG_LED LATFbits.LATF2

static bool safe = false, running = false, adcFault = false;
static bool startStable = true, startArmed = false;
static uint8_t safeTicks = 0, startTicks = 0;
static uint32_t pressCount = 0;
/* 0=BOOT, 1=START, 2=PAUSE, 3=ESTOP, 4=ADC_FAULT, 5=READY */
static uint8_t lastEvent = 0;
static bool logPending = true;
static uint16_t pot = 0, force = 0;
static uint8_t dacCode = 0;
static bool obj = false, pos = false, cmd = false;
static uint32_t cycles = 0;
static uint8_t cyclePhase = 0;
static uint16_t buzzerHalf = 0;
static bool buzzerOn = false;
static char logLine[224];
static uint16_t logIndex = 0;
static bool logBusy = false;

static void BuzzerSet(bool on)
{
    if (on == buzzerOn) return;
    PWM1_16BIT_SetSlice1Output1DutyCycleRegister(on ? buzzerHalf : 0u);
    PWM1_16BIT_LoadBufferRegisters();
    buzzerOn = on;
}

static void StopNow(void)
{
    SAFE_OUT = 0;
    RUN_OUT = 0;
    uint8_t event = adcFault ? 4u : 3u;
    if (lastEvent != event) {
        lastEvent = event;
        logPending = true;
    }
    safe = false;
    running = false;
    startArmed = false;
    safeTicks = 0;
    cyclePhase = 0;
    DAC1_SetOutput(0);
    dacCode = 0;
}

/* Immediately check the raw E-stop before/after peripheral work. */
static void CheckStop(void)
{
    if (ESTOP_RAW || adcFault) StopNow();
}

static void Init(void)
{
    SYSTEM_Initialize();
    /* MCC must already initialize RD2 as input and RD0/RD1 low.
     * Repeat the key direction/initialization settings here defensively. */
    SAFE_OUT = 0; RUN_OUT = 0;
    ANSELD &= (uint8_t)~0x1Fu;
    TRISD |= 0x1Cu;       /* RD2, RD3, RD4: input only */
    TRISD &= (uint8_t)~0x03u;
    ANSELB &= (uint8_t)~0x0Fu;
    TRISB |= 0x03u;
    TRISB &= (uint8_t)~0x0Cu;
    ANSELE &= (uint8_t)~0x01u;
    TRISE |= 0x01u;
    ANSELF &= (uint8_t)~0x04u;
    TRISF &= (uint8_t)~0x04u;
    ANSELA |= 0x03u;
    TRISA |= 0x03u;
    GREEN_LED = 0; RED_LED = 0; DEBUG_LED = 0;
    DAC1_SetOutput(0);
    /* Derive half duty from the configured PWM period (left aligned). */
    buzzerHalf = (uint16_t)(((uint32_t)(((uint16_t)PWM1PRH << 8) |
                        PWM1PRL) + 1UL) / 2UL);
    PWM1_16BIT_SetSlice1Output1DutyCycleRegister(0u);
    PWM1_16BIT_LoadBufferRegisters();
    /* ADCC: software-triggered, basic, single conversion; MCC configures clock. */
    CheckStop();
}

/* ADC channel numbers: ANA0 = 0x00, ANA1 = 0x01.
 * ADCON0 bit 0 is GO on this PIC. Bounded wait prevents hanging on ADC error.
 */
static bool ADCRead(uint8_t channel, uint16_t *value)
{
    uint16_t wait;
    ADPCH = channel;
    __delay_us(25);       /* acquisition after switching channels */
    ADCON0 |= 0x01u;
    for (wait = 0; wait < ADC_TIMEOUT_US; ++wait) {
        if (ESTOP_RAW) { StopNow(); }
        if ((ADCON0 & 0x01u) == 0u) {
            *value = (uint16_t)((((uint16_t)ADRESH << 8) | ADRESL) & 0x0FFFu);
            return true;
        }
        __delay_us(1);
    }
    ADCON0 &= (uint8_t)~0x01u;
    adcFault = true; StopNow();  /* latched until reset */
    return false;
}

/* Approximate 1 ms polling tick (actual duration includes loop work).
 * One accepted press toggles RUN; stable release is required for another.
 * Raw E-stop assertion has priority; release is filtered. No auto-restart.
 */
static void UpdateControls(void)
{
    bool pressed = START_RAW;
    bool newPress = false;
    if (pressed == startStable) {
        startTicks = 0;
    } else {
        uint8_t threshold = pressed ? PRESS_TICKS : RELEASE_TICKS;
        if (++startTicks >= threshold) {
            startStable = pressed;
            startTicks = 0;
            newPress = pressed;
        }
    }
    if (ESTOP_RAW || adcFault) { StopNow(); return; }
    if (!safe) {
        if (++safeTicks >= SAFE_RELEASE_TICKS) {
            safe = true;
            running = false;
            lastEvent = 5u;
            logPending = true;
        }
        /* Never accept a press in the same tick as safety recovery. */
        return;
    }
    if (!startStable && !pressed) startArmed = true;
    if (newPress && startArmed && !ESTOP_RAW && !adcFault) {
        running = !running;
        startArmed = false;
        ++pressCount;
        lastEvent = running ? 1u : 2u;
        logPending = true;
    }
}

static void UpdateOutputs(void)
{
    CheckStop();
#if TEST_MODE == 1
    /* Isolated hardware test: do not grant motion permission. */
    SAFE_OUT = 0; RUN_OUT = 0;
#else
    if (!safe) { SAFE_OUT = 0; RUN_OUT = 0; }
    else { SAFE_OUT = 1; RUN_OUT = running ? 1 : 0; }
#endif
    CheckStop();
}

static void UpdateAnalog(void)
{
    uint16_t p, f;
    if (!ADCRead(0x00u, &p)) return;
    if (!ADCRead(0x01u, &f)) return;
    pot = p; force = f;
    CheckStop();
    if (safe && !adcFault) {
        dacCode = (uint8_t)(((uint32_t)pot * DAC_LIMIT + 2047UL) / 4095UL);
    } else dacCode = 0;
    DAC1_SetOutput(dacCode);
    CheckStop();
}

static void ReadTeam(void)
{
    cmd = GRIP_CMD_IN;
    obj = OBJ_IN;
    pos = POS_IN;
}

/* Count a completed pick-and-place only after observing the full sequence:
 * no object -> at pick with object -> moving with object -> at place
 * with object -> release at place. Resets partial sequence on pause/stop.
 * It is a diagnostic count, not a substitute for actuator interlocks.
 */
static void UpdateCycle(void)
{
#if TEST_MODE == 3
    if (!safe || !running) { cyclePhase = 0; return; }
    switch (cyclePhase) {
        case 0: if (!obj && !pos) cyclePhase = 1; break;
        case 1: if (obj && pos) cyclePhase = 2; break;
        case 2: if (!obj) cyclePhase = 0;
                else if (!pos) cyclePhase = 3;
                break;
        case 3: if (!obj) cyclePhase = 0;
                else if (pos) cyclePhase = 4;
                break;
        case 4: if (!pos) cyclePhase = 0;
                else if (!obj) { ++cycles; cyclePhase = 0; }
                break;
        default: cyclePhase = 0; break;
    }
#endif
}

static void UpdateIndicators(uint16_t blink)
{
    bool alarm = !safe || adcFault;
    GREEN_LED = (!alarm && (running || blink < 250u)) ? 1 : 0;
    RED_LED = alarm ? 1 : 0;
    DEBUG_LED = DEBUG_RAW ? 1 : 0; /* Debug does not override E-stop. */
    BuzzerSet(alarm);
}

/* UART output is optional for operation. No busy-wait for TX or terminal.
 * Sends one character per loop, allowing continued E-stop checks. */
static void MakeLog(void)
{
    uint16_t speedMv = (uint16_t)((uint32_t)dacCode * DAC_REF_MV / 256UL);
    uint16_t forceMv = (uint16_t)((uint32_t)force * DAC_REF_MV / 4095UL);
    static const char * const eventNames[] = {
        "BOOT", "START", "PAUSE", "ESTOP", "ADC_FAULT", "READY"
    };
    if (logBusy) return;
    (void)snprintf(logLine, sizeof logLine,
        "P%u E=%u START=%u SAFE=%u RUN=%u LOCAL_RUN=%u POT=%u DAC=%u SPEEDmV=%u CMD=%u OBJ=%u POS=%u FORCE=%u FORCEmV=%u CYC=%lu ADCERR=%u PRESS=%lu EVENT=%s\r\n",
        (unsigned)TEST_MODE, (unsigned)ESTOP_RAW, (unsigned)START_RAW,
        (unsigned)SAFE_OUT, (unsigned)RUN_OUT, (unsigned)running,
        (unsigned)pot, (unsigned)dacCode, (unsigned)speedMv,
        (unsigned)cmd, (unsigned)obj, (unsigned)pos, (unsigned)force,
        (unsigned)forceMv, (unsigned long)cycles, (unsigned)adcFault,
        (unsigned long)pressCount, eventNames[lastEvent]);
    logIndex = 0;
    logBusy = true;
}

static void PumpLog(void)
{
    if (!logBusy) return;
    if (logLine[logIndex] == '\0') { logBusy = false; return; }
    if (UART1_IsTxReady()) UART1_Write((uint8_t)logLine[logIndex++]);
}

int main(void)
{
    uint16_t ticks = 0, blink = 0, analogTicks = 9;
    Init();
    while (1) {
        CheckStop();
        UpdateControls();
        UpdateOutputs();
        if (++analogTicks >= 10u) {
            analogTicks = 0;
            if (!adcFault) UpdateAnalog();
        }
        CheckStop();
        ReadTeam();
        UpdateCycle();
        UpdateIndicators(blink);
        if (++blink >= 500u) blink = 0;
        if (++ticks >= LOG_TICKS) { ticks = 0; logPending = true; }
        if (logPending && !logBusy) {
            logPending = false;
            MakeLog();
        }
        CheckStop();
        PumpLog();
        __delay_ms(1);
    }
}
