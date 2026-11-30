---
title: Microcontroller Code
---

# Microcontroller Code

## Overview

The User Controls & Safety subsystem uses a
PIC18F57Q43 Curiosity Nano programmed in C
using MPLAB X, XC8, and MCC Melody.

The firmware manages user inputs, safety control,
speed adjustment, status indicators, and team communication.

## Firmware Development

| Program | Description |
|---|---|
| Program 1 | Individual hardware testing |
| Program 2 | Team interface and UART testing |
| Program 3 | Final system verification firmware |

## Final Firmware — Revision B

The final firmware implements:

- Emergency stop monitoring
- Start/Pause button debouncing
- Latched RUN_REQ control
- Safe restart prevention
- ADC-based speed adjustment
- DAC speed command generation
- Team feedback monitoring
- LED and buzzer control
- UART debugging
- Pick-and-place cycle counting

## Team Interface

| Signal | PIC Pin | Direction |
|---|---|---|
| SAFE_OK | RD0 | Output |
| RUN_REQ | RD1 | Output |
| GRIP_CMD | RD2 | Input |
| OBJ_HELD | RD3 | Input |
| ARM_IN_POS | RD4 | Input |
| SPEED_SET | RA2 | Output |
| GRIP_FORCE | RA1 | Input |
| GND | GND | Common Ground |

## Safety Control

| State | SAFE_OK | RUN_REQ |
|---|---|---|
| Idle | 1 | 0 |
| Running | 1 | 1 |
| Paused | 1 | 0 |
| Emergency Stop | 0 | 0 |
| E-stop Released | 1 | 0 |

Releasing the emergency stop does not automatically
restart the system. A new Start command is required.

## UART Monitoring

UART1 operates at 9600 baud through RF0 and RF1.

PuTTY displays operating commands, ADC values,
DAC values, feedback signals, and diagnostic information.



## Verification Status

Firmware execution and UART monitoring have been demonstrated.

Physical interface voltage measurements, buzzer operation,
and complete team integration require further verification.

## Resources

- [Program 1 - Hardware Test](hardware_test.c)
- [Program 2 - Communication Test](team_communication_test.c)
- [Program 3 - Final Firmware Rev B](Team107_Checkoff_RevB.c)
- [Complete MPLAB X Project](Team107_UserControls_Final.zip)
