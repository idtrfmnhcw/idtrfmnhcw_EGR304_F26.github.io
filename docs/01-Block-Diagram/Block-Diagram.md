
---
title: Individual Block Diagram
tags:
- Block Diagram
- EGR304
---

## Overview

This block diagram describes the User Controls & Safety subsystem of the project.

The subsystem uses a Microchip PIC18F57Q43 Curiosity Nano to process user inputs and provide system safety and status outputs.

The main user-control inputs include:

* E-Stop Button
* Start / Pause Button
* Speed Knob (Potentiometer)

The main actuators and indicators include:

* Green LED for run status
* Red LED for fault or E-Stop indication
* Buzzer for audible warning

The subsystem receives its required power from the project power distribution system and distributes the appropriate supply voltage to the microcontroller and user-interface components.

The subsystem communicates with other project subsystems through Connector 1 using digital and analog signals.

The primary inter-system signals include SAFE_OK, RUN_REQ, GRIP_CMD, OBJ_HELD, ARM_IN_POS, SPEED_SET, GRIP_FORCE, and GND.

## Block Diagram

![User Controls and Safety Individual Block Diagram]<img width="805" height="681" alt="螢幕擷取畫面 2026-10-30 124431" src="https://github.com/user-attachments/assets/8ec44210-9675-47fb-a873-7b4eb69a36e5" />


## Functional Blocks and Product Requirements

The User Controls & Safety subsystem is organized
into functional blocks to support safe operation,
user interaction, and coordinated robotic motion.

| Functional Block | Implementation | Contribution to Product Requirements |
| --- | --- | --- |
| Emergency Stop | SW1, RB0 | Detects emergency-stop requests and supports motion inhibition. |
| Start/Pause | SW2, RB1 | Allows the operator to start or pause system operation. |
| Speed Adjustment | RV1, RA0, ADC | Provides adjustable operating speed. |
| Speed Command | RA2, DAC1 | Communicates the requested speed to the motion subsystem. |
| Grip Force Feedback | RA1, ADC | Monitors grip-force information from the gripper subsystem. |
| Status Indicators | RB2, RB3, RF2 | Provides visual operating and diagnostic feedback. |
| Audible Warning | RC4, PWM1, ULN2003A | Provides an audible warning during abnormal operating conditions. |
| Team Interface | J2, RD0-RD4, RA1, RA2 | Coordinates control commands and feedback between subsystems. |
| Power Regulation | J1, F1, L7805CV | Provides regulated external power for the buzzer circuit. |
| UART Debugging | RF0, RF1 | Supports firmware monitoring and troubleshooting. |

## Design Rationale

The subsystem separates user inputs, safety monitoring,
analog control, status feedback, and power regulation
into individual functional blocks.

The PIC18F57Q43 processes user commands and communicates
with the other subsystems through a dedicated eight-pin
interface.

This modular architecture simplifies hardware testing,
firmware development, troubleshooting, and system
integration.

The emergency-stop function is implemented through
firmware-based monitoring and does not constitute an
independent safety-rated hardware shutdown circuit.

## Final Design Updates

The final design incorporates the following updates:

- ULN2003A buzzer driver replacing the original
  2N3904 transistor driver.
- PWM buzzer control through RC4.
- ADC and DAC interfaces for analog control and feedback.
- Dedicated digital and analog team communication signals.
- UART monitoring for subsystem verification.
- Additional debugging and measurement features.

- 
## Resources

- [Download Individual Block Diagram Source Files](Individual_Block_Diagram_Source.zip)


