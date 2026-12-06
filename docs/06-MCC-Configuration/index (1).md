---
title: MCC Configuration
---

# MCC Configuration


## Overview

This page documents the final MPLAB Code Configurator
(MCC) settings for the User Controls & Safety subsystem.

The subsystem uses a Microchip PIC18F57Q43 Curiosity
Nano programmed using MPLAB X, XC8, and MCC Melody.

The configured peripherals include:

- System Clock
- Digital GPIO
- Analog-to-Digital Converter (ADCC)
- Digital-to-Analog Converter (DAC1)
- UART1 Communication
- 16-bit PWM1

These configurations support user input processing,
emergency-stop monitoring, speed adjustment,
status indicators, audible warnings, and
team communication.

The configuration is consistent with the revised
schematic and Revision B application firmware.


## 1. System Clock Configuration

The system clock is configured to use **HFINTOSC at 64 MHz with a clock divider of 1**, giving a system clock frequency of **64 MHz**. This clock provides the timing source for the enabled microcontroller peripherals.

![MCC system clock configuration](MCC_01_Clock.png)

*Figure 1. HFINTOSC clock source and divider settings.*

## 2. Pin Assignment and GPIO Configuration

The MCC Pin Manager assigns digital and analog functions to the pins used by the subsystem. The following table summarizes the assignments shown in the screenshots and reflected in the current schematic.

| PIC Pin | Signal / Function | Direction | Peripheral |
|---|---|---|---|
| RA0 | POT_ADC | Input | ADCC |
| RA1 | GRIP_FORCE | Input | ADCC |
| RA2 | SPEED_SET | Output | DAC1 |
| RB0 | E_STOP | Input | GPIO |
| RB1 | START_PAUSE | Input | GPIO |
| RB2 | LED_GREEN | Output | GPIO |
| RB3 | LED_RED | Output | GPIO |
| RC4 | BUZZER_ENABLE | Output | PWM1 |
| RD0 | SAFE_OK | Output | GPIO |
| RD1 | RUN_REQ | Output | GPIO |
| RD2 | GRIP_CMD | Input | GPIO |
| RD3 | OBJ_HELD | Input | GPIO |
| RD4 | ARM_IN_POS | Input | GPIO |
| RE0 | DEBUG_SW | Input | GPIO |
| RF0 | UART_TX | Output | UART1 |
| RF1 | UART_RX | Input | UART1 |
| RF2 | DEBUG_LED | Output | GPIO |
![MCC pin assignments, analog and peripheral functions](MCC_02_Pin_Assignment1.png)

*Figure 2. Pin Manager assignments for UART, ADC, DAC, PWM, and selected digital inputs.*

![MCC pin assignments, digital inputs and outputs](MCC_02_Pin_Assignment2.png)


### GPIO Initialization and Input Polarity

| Signal | Active State | Function |
| --- | --- | --- |
| E_STOP | HIGH | Emergency-stop request |
| START_PAUSE | LOW | Start/Pause button pressed |
| DEBUG_SW | LOW | Debug switch activated |
| SAFE_OK | HIGH | Safety conditions satisfied |
| RUN_REQ | HIGH | System operation requested |

SAFE_OK and RUN_REQ are initialized to LOW
during firmware initialization.

The application firmware implements button
debouncing, emergency-stop monitoring,
and restart prevention.


*Figure 3. Additional GPIO input and output assignments for controls, status signals, and debugging.*


## 3. ADC Configuration

The ADCC peripheral operates in basic mode
with software-triggered conversions and
right-aligned results.

| Parameter | Configuration |
| --- | --- |
| Resolution | 12-bit |
| ADC Range | 0-4095 |
| Positive Reference | VDD |
| Negative Reference | VSS |
| ANA0 (RA0) | POT_ADC |
| ANA1 (RA1) | GRIP_FORCE |

The application firmware selects the appropriate
ADC channel to read the speed potentiometer
and grip-force feedback voltage.

The estimated input voltage is calculated as:

$$
V_{ADC}\approx\frac{ADC}{4095}V_{REF}
$$

The firmware also implements an ADC conversion
timeout to prevent indefinite waiting during
a conversion fault.

ADC readings are displayed through UART
for subsystem monitoring and verification.

![MCC ADCC configuration](MCC_03_ADC.png)

*Figure 4. ADCC configuration and voltage references.*



## 4. DAC Configuration

DAC1 generates the analog speed command
through RA2 (SPEED_SET).

| Parameter | Configuration |
| --- | --- |
| Peripheral | DAC1 |
| Output Pin | RA2 |
| Resolution | 8-bit |
| Positive Reference | VDD |
| Negative Reference | VSS |
| Nominal Reference Voltage | 5 V |
| Software DAC Limit | 163 |
| Maximum Calculated Output | 3.184 V |

The application firmware scales the 12-bit
potentiometer ADC reading to the limited
DAC output range.

$$
DAC_{code}\approx\frac{ADC}{4095}\times163
$$

The corresponding output voltage is:

$$
V_{DAC}=\frac{DAC_{code}}{256}V_{REF}
$$

The calculated maximum DAC output is
3.184 V with a nominal 5 V reference,
or 2.101 V with a 3.3 V reference.

The actual output depends on the
configured Nano target voltage and
connected electrical load.

The software speed-command limit is set
to a nominal 3.2 V to provide margin below
the team's 3.3 V speed-command limit.

The DAC output is set to zero during
emergency-stop and ADC fault conditions.

During idle and paused states, the speed
command remains adjustable when safety
conditions are satisfied.

Actual DAC voltage must be verified under
the connected subsystem load.

![MCC DAC1 configuration](MCC_03_DAC.png)

*Figure 5. DAC1 output and voltage references.*


## 5. UART Communication Configuration

UART1 is configured for 9600 baud, 8 data bits,
no parity, and one stop bit (8N1).

RF0 is assigned as UART TX and RF1 as UART RX
to support the Curiosity Nano's onboard USB CDC interface.

PuTTY is used to monitor the operating state,
ADC measurements, DAC commands, and team interface signals.

UART monitoring has been successfully demonstrated
on the physical Curiosity Nano.

UART is used for debugging only. Team communication
uses the separate eight-pin parallel interface.

![Final UART Configuration](MCC_UART_Final.png)
*Figure 6. Final UART1 configuration for USB CDC monitoring.*


## 6. PWM Buzzer Control

The 16-bit PWM1 peripheral generates the
control signal for the ULN2003A buzzer driver
through RC4 (BUZZER_ENABLE).

| Parameter | Configuration |
| --- | --- |
| Peripheral | 16-bit PWM1 |
| Output Pin | RC4 |
| Clock Source | FOSC (64 MHz) |
| Alignment | Left-aligned |
| PWM Frequency | 4 kHz |
| PWM Period | 250 us |
| Initial Duty Cycle | 0% |
| Warning Duty Cycle | Approximately 50% |

The application firmware enables the PWM output
during warning conditions and disables it
during normal operation.

The buzzer circuit was successfully operated
during hardware verification.

Subsequent physical damage to the JP1 connector
affected the reliability of the control signal
connection between the microcontroller and
the ULN2003A driver.

![MCC 16-bit PWM clock configuration](MCC_05_PWM1.png)

*Figure 7. PWM1 clock configuration.*

![MCC 16-bit PWM frequency and duty cycle](MCC_05_PWM2.png)

*Figure 8. PWM1 frequency and initial duty cycle.*


## 7. Build Verification

The MPLAB X output shows **BUILD SUCCESSFUL**, indicating that the project compiled with the selected configuration. A successful build does **not** establish that the external circuitry, safety response, or inter-board signals have been tested successfully.

![MPLAB X successful build output](MCC_06_Build_Success.png)

*Figure 9. Successful MPLAB X project build.*
The Revision B application firmware was also
executed on the physical Curiosity Nano,
with subsystem status information monitored
through PuTTY.


## 8. Final Configuration and Verification Summary

| Function | Configuration / Verification Status |
| --- | --- |
| System Clock | Configured at 64 MHz |
| GPIO | Configured for user controls and team interface |
| ADCC | Configured for RA0 and RA1 |
| DAC1 | Software-limited speed command through RA2 |
| UART1 | Successfully demonstrated through PuTTY |
| PWM1 | Buzzer operation previously demonstrated |
| MPLAB X Build | Successful |
| JP1 Connector | Physical damage affects connection reliability |
| Team Communication | Digital and analog signal transmission and reception verified |

The MCC configuration supports the application
firmware and the documented subsystem architecture.

Firmware execution and UART monitoring have
been demonstrated on the physical hardware.

The buzzer also operated successfully before
physical damage occurred at the JP1 connector.

Remaining limitations include connector reliability,
electrical interface measurements, and complete
system-level verification.

## Resources

- [Microcontroller Code](../08%20Microcontroller%20Code/index.md)
- [Schematic Design](../04-Schematic/schematic.md)
- [PCB Design](../07-PCB-Design/index.md)
