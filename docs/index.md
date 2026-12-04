
---
title: Welcome
tags:
  - EGR304
  - Final Report
  - User Controls and Safety
---

<center>
<font size="6">Dunyue Yang — Individual Datasheet</font><br>
<font size="8">Simple Educational Robotic Arm</font><br>
<font size="5">Team 107</font><br>

**EGR 304 — Embedded Systems Design**

**Final Report — Fall 2026**

Arizona State University
</center>

## Introduction

This individual datasheet documents the final design,
development, implementation, and verification of the
User Controls & Safety subsystem for Team 107's
Simple Educational Robotic Arm.

The subsystem provides user control, emergency-stop
monitoring, adjustable speed commands, operating
status indicators, and communication with the
other robotic subsystems.

## Project Summary

The Simple Educational Robotic Arm is a low-cost
educational system designed to perform automated
pick-and-place tasks.

The system consists of three subsystems:

1. Arm Motion Control
2. Gripper & Object Handling
3. User Controls & Safety

Each subsystem uses a PIC18F57Q43 Curiosity Nano
microcontroller.

For additional project information, please visit the
[Team 107 Project Report](https://egr304-2026-f-107.github.io/).

## My Contribution

I am responsible for the hardware and firmware
development of the User Controls & Safety subsystem.

The major subsystem functions include:

- Emergency-stop monitoring
- Start/Pause control
- ADC-based speed adjustment
- DAC speed command generation
- Grip-force feedback monitoring
- Green, red, and debug LED indicators
- ULN2003A buzzer driver with PWM control
- External 5 V power regulation
- Team communication interface
- UART debugging and system monitoring

## Final Design Summary

| Design Item | Version |
| --- | --- |
| Microcontroller | PIC18F57Q43 Curiosity Nano |
| Schematic | Revision C |
| PCB Design | Revision A.1 |
| Firmware | Revision B |
| ECAD Software | KiCad 10.0 |
| Firmware Development | MPLAB X, XC8, MCC Melody |

The subsystem progressed from initial concept development
to schematic design, PCB manufacturing, physical assembly,
firmware development, and subsystem verification.

This datasheet presents the design decisions, hardware
implementation, verification results, and recommendations
for future hardware improvements.

