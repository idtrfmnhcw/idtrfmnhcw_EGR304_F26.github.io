
---
title: Schematic
---

# User Controls and Safety Subsystem

## Overview

This schematic describes the User Controls and Safety Subsystem of our robotic system. The subsystem uses a PIC18F57Q43 Curiosity Nano microcontroller to process user inputs, monitor emergency-stop requests, control status indicators, generate audible alerts, and communicate with other robotic subsystems.

The main functional blocks include power regulation, emergency-stop monitoring, start/pause control, speed adjustment, LED indicators, a ULN2003A buzzer driver, communication interfaces, and debugging and expansion features.

The schematic has been reorganized using descriptive net labels to improve readability, simplify signal tracing, and reduce unnecessary wiring across the drawing.

## Complete Schematic — Revision C

![User Controls and Safety Schematic Rev C](Schematic_RevC.png)

**Figure 1:** Revised schematic of the User Controls and Safety Subsystem, including the updated buzzer driver and reorganized signal connections.


[View High-Resolution Schematic](EGR304_User_Controls_Schematic_RevC.pdf)

## Circuit Architecture


### 1. Power Regulation

The subsystem is designed to receive a nominal
9 V DC input through the J1 barrel jack connector.

F1 provides overcurrent protection, while U2
(L7805CV) regulates the external input voltage
to generate the +5V_EXT supply rail.

C1, C2, and C3 provide input and output filtering
to improve voltage stability.

The PIC18F57Q43 Curiosity Nano is powered through
USB, while the external buzzer circuit receives
power from the regulated +5V_EXT rail.

The two power circuits share a common ground,
while their positive supply rails remain separate.

The power requirements and regulator thermal
considerations are documented in the
[Power Budget](../05-Power-Budget/Power-Budget.md)
section.


### 2. Microcontroller

The PIC18F57Q43 Curiosity Nano serves as the main controller for the subsystem.

It reads user inputs through digital GPIO and ADC connections, generates control outputs, operates status indicators, and communicates with other robotic subsystems.

A custom KiCad symbol and footprint were created for the Curiosity Nano development board.

Descriptive net labels connect the microcontroller to the other functional blocks, improving the organization and readability of the schematic.

### 3. Emergency-Stop Monitoring

SW1 is a normally closed emergency-stop switch.

R1 provides a pull-up resistor, while C5 provides input filtering.

Under normal conditions, the switch holds the E_STOP signal LOW. When the switch opens, the signal is pulled HIGH.

The E_STOP signal is connected to RB0 of the microcontroller, allowing the firmware to detect a stop request.

J6 provides an external connection for the physical emergency-stop switch.

This circuit provides stop-request monitoring but does not replace an independent, safety-rated hardware shutdown system.

### 4. Start/Pause and Speed Control

SW2 provides the start/pause input.

R2 and C4 form a pull-up and RC filtering circuit for the START_PAUSE signal, which is connected to RB1.

RV1 is a 10 kΩ potentiometer used to adjust the requested operating speed.

The potentiometer generates an adjustable analog voltage. R3 and C7 provide filtering before the POT_ADC signal reaches RA0, which is configured as an ADC input.

The microcontroller processes the analog speed request and can generate a corresponding speed command through RA2 using the SPEED_SET signal.

POT_ADC and SPEED_SET are separate signals: POT_ADC represents the user's speed adjustment input, while SPEED_SET provides the speed command to the connected subsystem.

### 5. Status Indicators

Green and red LEDs provide visual indications of system operating conditions.

Each LED includes a current-limiting resistor to prevent excessive current.

The green LED is controlled through RB2, while the red LED is controlled through RB3.

An additional debug LED is connected through RF2 to support circuit testing and troubleshooting.



### 6. ULN2003A Buzzer Driver

The original buzzer circuit used a 2N3904 transistor.
Following instructor feedback, the design was updated
to use a ULN2003A Darlington driver IC.

The PIC18F57Q43 generates a 4 kHz PWM control
signal through RC4 using the PWM1 peripheral.

JP1 connects the BUZZER_ENABLE signal to the
first input channel of the ULN2003A.

The corresponding output channel provides
low-side switching for the CPT-1407-5TH passive
piezoelectric buzzer.

The buzzer circuit uses the external regulated
5 V supply.

A pull-down resistor establishes a defined logic
state when the control signal is disconnected.
Unused driver inputs are also held LOW.

#### Hardware Verification

The buzzer circuit was successfully operated
during hardware testing, demonstrating the
functionality of the PWM control and ULN2003A
driver circuit.

However, the JP1 connector pin was subsequently
damaged by accidental physical impact, resulting
in an unreliable electrical connection.

The current limitation is associated with physical
connector damage rather than a demonstrated
failure of the original buzzer circuit design.

[ULN2003A Datasheet](https://www.ti.com/lit/ds/symlink/uln2003a.pdf)

[CPT-1407-5TH Datasheet](https://www.sameskydevices.com/product/resource/cpt-1407-5th.pdf)


### 7. Team Communication

The User Controls and Safety Subsystem communicates with other robotic subsystems through the J2 team interface connector and the additional UART connectors.

The communication interfaces are designed to exchange safety conditions, operating commands, speed references, and feedback signals.

#### J2 — Team Interface

J2 provides an eight-pin interface containing digital control signals, analog signals, and a common ground reference.

| Signal | PIC Pin | Direction | Signal Type | Function |
|---|---|---|---|---|
| SAFE_OK | RD0 | Output | Digital | Indicates whether the safety conditions permit system operation. |
| RUN_REQ | RD1 | Output | Digital | Sends the requested run or pause state. |
| GRIP_CMD | RD2 | Input | Digital | Receives the gripper operation command from the Arm Motion Control subsystem. |
| OBJ_HELD | RD3 | Input | Digital | Receives feedback indicating whether an object is held. |
| ARM_IN_POS | RD4 | Input | Digital | Receives feedback indicating whether the robotic arm has reached its required position. |
| SPEED_SET | RA2 | Output | Analog (DAC) | Provides the requested operating speed as an analog voltage. |
| GRIP_FORCE | RA1 | Input | Analog (ADC) | Receives the gripper force feedback voltage. |
| GND | GND | Reference | Ground | Provides a common voltage reference between subsystems. |

All signal directions are defined relative to the User Controls and Safety Subsystem.

The digital signals communicate operating commands and system status. The analog signals provide speed-control and grip-force information.

The final signal definitions and connector assignments must remain consistent with the team connection table.


#### UART Communication

The subsystem includes physical UART connection
points and an onboard USB CDC debugging interface.

| Interface | TX Pin | RX Pin | Purpose |
| --- | --- | --- | --- |
| J3 / J4 | RC2 | RC3 | Original PCB UART connections |
| USB CDC | RF0 | RF1 | Active UART1 debugging interface |

The final firmware uses RF0 and RF1 for serial
monitoring through the Curiosity Nano's onboard
USB CDC interface.

UART1 is configured as follows:

- Baud rate: 9600 bps
- Data bits: 8
- Parity: None
- Stop bits: 1
- Hardware flow control: None

PuTTY is used to monitor subsystem operating
states, ADC measurements, DAC commands,
and digital interface signals.

The original PCB connections to RC2 and RC3
remain unchanged.

The active team communication interface is J2,
which uses digital and analog signals independently
of the UART debugging interface.


#### MCC Configuration Reference

The microcontroller pin assignments, GPIO settings, ADC, DAC, UART, and PWM configurations are documented on the following page:

[View MCC Configuration](../06-MCC-Configuration/index%20%281%29.md)

#### Team Documentation

[Team 107 Project Website](https://egr304-2026-f-107.github.io/EGR304-2026-F-107.github.io/)

The team connection table should be used as the reference for final subsystem integration.


### 8. Debugging and Expansion

SW3 provides an additional debugging input through the DEBUG_SW signal, connected to RE0.

The debug input includes a pull-up resistor and an RC filtering capacitor.

J5 provides access to the external 5 V supply, ground, and spare GPIO connections for future expansion.

Test points are included at selected circuit nodes to support voltage measurements, debugging, and signal verification during hardware testing.

These features improve the flexibility and maintainability of the subsystem during development.


## Subsystem Functional Summary

The following table summarizes the major functions implemented by the User Controls and Safety Subsystem.

| Functional Block | Components / Interface | PIC Pin | Main Function |
|---|---|---|---|
| Power Regulation | J1, F1, U2 | N/A | Generates the regulated external 5 V supply. |
| Emergency Stop | SW1, J6 | RB0 | Detects an emergency-stop request. |
| Start/Pause | SW2 | RB1 | Receives the user operating command. |
| Speed Adjustment | RV1 | RA0 | Reads the requested speed through the ADC. |
| Speed Command | J2 | RA2 | Generates the analog speed command through the DAC. |
| Green LED | D1 | RB2 | Indicates operating status. |
| Red LED | D2 | RB3 | Indicates warning or stop status. |
| Debug LED | D3 | RF2 | Supports hardware and firmware testing. |
| Buzzer Driver | U3, JP1, BZ1 | RC4 | Generates an audible warning using PWM control. |
| Team Communication | J2 | RD0-RD4, RA1, RA2 | Exchanges commands and feedback with other subsystems. |
| UART Connections | J3, J4 | RC2, RC3 | Original PCB serial connection points. |
| USB CDC Debugging | Curiosity Nano | RF0, RF1 | Active UART1 monitoring through PuTTY. |
| Debug Input | SW3 | RE0 | Provides an additional hardware test input. |
| Expansion Interface | J5 | Spare GPIO | Provides additional connection points. |

The hardware verification process evaluates the implementation of these functional blocks on the fabricated PCB.


#### Test Point Summary

PCB Revision A.1 includes eight test-point
locations for electrical measurements and
subsystem troubleshooting.

| Reference | Signal | Function |
| --- | --- | --- |
| TP1 | VIN_FUSED | Fused input voltage |
| TP2 | +5V_EXT | Regulated external 5 V |
| TP3 | GND | Ground reference |
| TP4 | GND | Ground reference |
| TP5 | START_PAUSE | User control signal |
| TP6 | POT_ADC | Speed potentiometer voltage |
| TP7 | GRIP_FORCE | Grip-force feedback voltage |
| TP8 | SPEED_SET | DAC speed command voltage |

TP7 was added in PCB Revision A.1 to improve
access to the grip-force feedback signal.

These test points support power verification,
signal measurements, and hardware troubleshooting.


For detailed peripheral configurations, refer to the [MCC Configuration](../06-MCC-Configuration/index%20%281%29.md) page.



## Design Revision History

| Revision | Design Changes |
| --- | --- |
| Schematic Rev A | Initial design using a 2N3904 transistor for buzzer switching. |
| Schematic Rev B | Replaced the transistor driver with the ULN2003A driver IC. |
| Schematic Rev C | Improved schematic organization, net labels, and functional circuit separation. |
| PCB Rev A.1 | Added TP7 for grip-force feedback measurement. |
| Firmware Rev B | Updated peripheral configuration, UART debugging, and subsystem control logic. |

Schematic Revision C passed the KiCad Electrical
Rules Check (ERC).

The revised design supports PCB implementation,
hardware debugging, and subsystem integration.


## Hardware Implementation Status

The subsystem PCB has been manufactured and
assembled for hardware and firmware verification.

The schematic serves as the reference for component
installation, power measurements, signal tracing,
and microcontroller configuration.

The verification process includes:

- External power supply verification
- Microcontroller programming
- Emergency-stop and Start/Pause testing
- Status LED testing
- ADC and DAC verification
- PWM buzzer testing
- UART monitoring through PuTTY
- Team interface verification

The schematic, PCB layout, and firmware
documentation provide the design references
for subsystem implementation and troubleshooting.

Detailed test results and remaining hardware
limitations are documented in the
[PCB Design](../07-PCB-Design/index.md) section.

The application firmware is documented in the
[Microcontroller Code](../08%20Microcontroller%20Code/index.md)
section.



## Resources

- [Download Schematic RevC PDF](EGR304_User_Controls_Schematic_RevC.pdf)
- [Download KiCad Project RevC ZIP](EGR304_User_Controls_Project_RevC.zip)
- [View Schematic RevC PNG](Schematic_RevC.png)
