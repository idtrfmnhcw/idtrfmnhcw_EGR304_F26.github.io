
---
title: Microcontroller Code
---

# User Controls & Safety — Microcontroller Code

## 1. Overview

The User Controls & Safety subsystem uses a
PIC18F57Q43 Curiosity Nano programmed in C
using MPLAB X, XC8, and MCC Melody.

The firmware manages user inputs, safety
monitoring, speed adjustment, status indicators,
audible warnings, and team communication.

## 2. Firmware Development

| Program | File | Purpose |
| --- | --- | --- |
| Program 1 | hardware_test.c | Individual hardware testing |
| Program 2 | team_communication_test.c | Team interface testing |
| Program 3 | system_verification.c | Initial system verification |
| Program 3 Rev B | Team107_Checkoff_RevB.c | Final revised firmware |

Program 1 holds SAFE_OK and RUN_REQ LOW
during isolated hardware testing.

Program 2 supports communication and
interface verification.

Program 3 supports subsystem integration,
safety control, and cycle tracking.

Revision B improves Start/Pause operation,
restart prevention, and UART diagnostics.

## 3. Final Firmware — Revision B

The final application firmware implements:

- Emergency-stop monitoring
- Start/Pause button debouncing
- Latched run-state control
- Restart prevention
- ADC-based speed adjustment
- DAC speed command generation
- Team feedback monitoring
- LED and PWM buzzer control
- Non-blocking UART monitoring
- Pick-and-place cycle tracking

### Main Firmware Functions

| Function | Description |
| --- | --- |
| Init() | Initializes the system and peripherals |
| CheckStop() | Checks emergency-stop and ADC fault conditions |
| StopNow() | Clears safety permission, run request, and DAC output |
| UpdateControls() | Processes Start/Pause and safety states |
| UpdateOutputs() | Updates SAFE_OK and RUN_REQ |
| ADCRead() | Performs ADC channel conversion |
| UpdateAnalog() | Processes potentiometer and grip-force inputs |
| ReadTeam() | Reads team interface feedback |
| UpdateCycle() | Tracks the pick-and-place sequence |
| UpdateIndicators() | Controls LEDs and audible warnings |
| BuzzerSet() | Updates the PWM duty cycle |
| MakeLog() | Generates UART diagnostic messages |
| PumpLog() | Transmits UART data without blocking the main loop |

## 4. Firmware Operation

The main loop continuously monitors the
emergency-stop input, processes user commands,
reads analog and digital feedback, and
updates the subsystem outputs.

```mermaid
flowchart TD
    A[System Start] --> B[Initialize System and Peripherals]
    B --> C[Check Emergency Stop and ADC Fault]
    C --> D{Fault Detected?}
    D -->|Yes| E[Disable SAFE and RUN and Clear DAC]
    D -->|No| F[Update Start and Pause Control]
    F --> G[Update Digital and Analog Signals]
    E --> H[Update LEDs and Buzzer]
    G --> H
    H --> I[Update Cycle Tracking and UART]
    I --> C
```

*Figure 1. Simplified Revision B firmware flowchart.*

## 5. Safety Control

The emergency-stop signal is active HIGH,
while the Start/Pause button is active LOW.

| State | SAFE_OK | RUN_REQ |
| --- | --- | --- |
| Initialization | 0 | 0 |
| Idle | 1 | 0 |
| Running | 1 | 1 |
| Paused | 1 | 0 |
| Emergency Stop | 0 | 0 |
| ADC Fault | 0 | 0 |
| E-Stop Released and Safety Restored | 1 | 0 |

Releasing the emergency stop does not
automatically restart the system.

A new Start command is required after
the safety conditions are restored.

The Start/Pause input uses software
debouncing and latched run-state control.

The emergency-stop implementation is intended
for an educational prototype and is not
an independent safety-rated shutdown system.

## 6. Analog Signal Processing

The ADCC peripheral reads the following
analog input channels:

| Signal | Pin | Function |
| --- | --- | --- |
| POT_ADC | RA0 | Speed potentiometer input |
| GRIP_FORCE | RA1 | Grip-force feedback |
| SPEED_SET | RA2 | DAC speed command output |

The 12-bit ADC provides a digital result
between 0 and 4095.

The estimated input voltage is:

$$
V_{ADC}\approx\frac{ADC}{4095}V_{REF}
$$

The firmware scales the potentiometer value
to a limited 8-bit DAC output range.

$$
DAC_{code}\approx\frac{ADC}{4095}\times163
$$

$$
V_{DAC}=\frac{DAC_{code}}{256}V_{REF}
$$

With a nominal reference voltage of 5 V,
the maximum calculated DAC output is
approximately 3.184 V.

The speed-command voltage remains adjustable
when safety conditions permit operation.

During an emergency-stop or ADC fault
condition, the DAC output is set to zero.

## 7. Team Communication Interface

The subsystem exchanges digital and analog
signals through the J2 eight-pin connector.

| Signal | PIC Pin | Direction | Function |
| --- | --- | --- | --- |
| SAFE_OK | RD0 | Output | Safety permission |
| RUN_REQ | RD1 | Output | Run/Pause request |
| GRIP_CMD | RD2 | Input | Gripper command monitoring |
| OBJ_HELD | RD3 | Input | Object-held feedback |
| ARM_IN_POS | RD4 | Input | Arm position feedback |
| SPEED_SET | RA2 | Output | Analog speed command |
| GRIP_FORCE | RA1 | Input | Analog force feedback |
| GND | GND | Reference | Common ground |

Signal transmission and reception were
successfully demonstrated during subsystem
functional verification.

## 8. UART Monitoring

The final firmware uses UART1 through the
Curiosity Nano USB CDC interface.

| Parameter | Configuration |
| --- | --- |
| TX Pin | RF0 |
| RX Pin | RF1 |
| Baud Rate | 9600 bps |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Terminal Software | PuTTY |

### UART Diagnostic Variables

| Variable | Description |
| --- | --- |
| P | Selected test mode |
| E | Emergency-stop status |
| START | Start/Pause button status |
| SAFE | Safety output state |
| RUN | Run-request output state |
| LOCAL_RUN | Internal running state |
| POT | Potentiometer ADC reading |
| DAC | DAC register value |
| SPEEDmV | Calculated speed command in millivolts |
| CMD | Gripper command input |
| OBJ | Object-held feedback |
| POS | Arm-position feedback |
| FORCE | Grip-force ADC reading |
| FORCEmV | Calculated grip-force voltage in millivolts |
| CYC | Completed cycle counter |
| ADCERR | ADC conversion error status |
| PRESS | Accepted button-press counter |
| EVENT | Most recent firmware event |

UART monitoring supports real-time
subsystem debugging without requiring
the terminal for normal operation.

## 9. Status Indicators and Buzzer

| Component | Function |
| --- | --- |
| Green LED | Operating or ready-state indication |
| Red LED | Safety warning or fault indication |
| Debug LED | Debug switch indication |
| Buzzer | Audible warning |

The buzzer is controlled through PWM1
on RC4 using a configured frequency
of 4 kHz.

The application firmware uses approximately
50% duty cycle during warning conditions
and 0% during normal operation.

The buzzer successfully operated during
hardware verification before physical
damage occurred at the JP1 connector.

## 10. Functional Verification Results

| Function | Result |
| --- | --- |
| Emergency-stop monitoring | Pass |
| Start/Pause control | Pass |
| Restart prevention | Pass |
| ADC and DAC functions | Pass |
| Status indicators | Pass |
| Buzzer operation | Pass before JP1 damage |
| Team signal transmission | Pass |
| Team signal reception | Pass |
| UART monitoring | Pass |

The application firmware successfully
demonstrated user control, safety monitoring,
analog signal processing, and bidirectional
team communication.

The remaining hardware limitation is the
physical damage to the JP1 connector.

## 11. Conclusion

The Revision B firmware provides the
embedded control logic required for the
User Controls & Safety subsystem.

The combination of GPIO, ADC, DAC, PWM,
and UART peripherals supports user
interaction, safety monitoring, speed
control, and subsystem communication.

## Resources

### Firmware Source Code

- [Program 1 - Hardware Test](hardware_test.c)
- [Program 2 - Team Communication Test](team_communication_test.c)
- [Program 3 - Initial System Verification](system_verification.c)
- [Program 3 - Final Firmware Rev B](Team107_Checkoff_RevB.c)

### Related Documentation

- [MCC Configuration](../06-MCC-Configuration/index%20%281%29.md)
- [Schematic Design](../04-Schematic/schematic.md)
- [PCB Design](../07-PCB-Design/index.md)


### Complete MPLAB X Project

The complete MPLAB X project includes the final
Revision B application firmware, MCC-generated
peripheral drivers, project configuration files,
and build outputs.

| Development Environment | Version |
| --- | --- |
| MPLAB X IDE | v6.35 |
| XC8 Compiler | v4.00 |
| Microcontroller | PIC18F57Q43 |
| Firmware | Revision B |
| Test Mode | 3 |

- [Download Final MPLAB X Project ZIP](Team107_UserControls_Final.zip)

