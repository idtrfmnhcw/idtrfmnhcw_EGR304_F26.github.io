
---
title: Appendix
---

# Appendix — Supporting Information

## Appendix A. Abbreviations

| Abbreviation | Definition |
| --- | --- |
| MCU | Microcontroller Unit |
| PCB | Printed Circuit Board |
| GPIO | General-Purpose Input/Output |
| ADC | Analog-to-Digital Converter |
| DAC | Digital-to-Analog Converter |
| PWM | Pulse-Width Modulation |
| UART | Universal Asynchronous Receiver/Transmitter |
| CDC | Communications Device Class |
| MCC | MPLAB Code Configurator |
| BOM | Bill of Materials |
| ERC | Electrical Rules Check |
| DRC | Design Rules Check |
| DFM | Design for Manufacturing |
| ECAD | Electronic Computer-Aided Design |
| NC | Normally Closed |
| NO | Normally Open |
| E-Stop | Emergency Stop |

## Appendix B. Final Pin Assignment

| PIC Pin | Signal | Direction |
| --- | --- | --- |
| RA0 | POT_ADC | Input |
| RA1 | GRIP_FORCE | Input |
| RA2 | SPEED_SET | Output |
| RB0 | E_STOP | Input |
| RB1 | START_PAUSE | Input |
| RB2 | LED_GREEN | Output |
| RB3 | LED_RED | Output |
| RC4 | BUZZER_ENABLE | Output |
| RD0 | SAFE_OK | Output |
| RD1 | RUN_REQ | Output |
| RD2 | GRIP_CMD | Input |
| RD3 | OBJ_HELD | Input |
| RD4 | ARM_IN_POS | Input |
| RE0 | DEBUG_SW | Input |
| RF0 | UART_TX | Output |
| RF1 | UART_RX | Input |
| RF2 | DEBUG_LED | Output |

The table describes the original hardware
implementation and Revision B firmware.

## Appendix C. Design Revision History

| Revision | Description |
| --- | --- |
| Schematic Rev A | Initial subsystem design |
| Schematic Rev B | ULN2003A buzzer driver implementation |
| Schematic Rev C | Revised schematic organization and signal definitions |
| PCB Rev A | Initial PCB design |
| PCB Rev A.1 | Added TP7 and updated PCB documentation |
| Firmware Rev B | Revised Start/Pause and safety-control logic |
| Hardware V2.0 | Proposed H-bridge driver and hardware reliability improvements |

## Appendix D. Hardware Verification Summary

| Function | Result |
| --- | --- |
| Emergency Stop | Pass |
| Start/Pause | Pass |
| Speed Adjustment | Pass |
| ADC and DAC | Pass |
| Status Indicators | Pass |
| Team Signal Transmission | Pass |
| Team Signal Reception | Pass |
| UART Monitoring | Pass |
| Buzzer Operation | Pass before JP1 damage |
| JP1 Connector | Physical damage |
| Hardware V2.0 | Proposed design |

## Appendix E. Known Limitations

The original subsystem successfully passed
functional verification.

Subsequent physical damage to JP1 affected
the reliability of the buzzer connection.

Additional quantitative electrical measurements
would improve the verification documentation.

The emergency-stop function is implemented
through firmware and is not an independent
safety-rated shutdown system.

Hardware Version 2.0 proposes improvements
to address the identified hardware limitations.

## Additional Resources

- [Project Resources](../10-Resources/index.md)
- [PCB Design and Verification](../07-PCB-Design/index.md)
- [Microcontroller Code](../08%20Microcontroller%20Code/index.md)
- [Hardware Version 2.0](../09-Hardware-V2/index.md)
