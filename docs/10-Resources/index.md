
---
title: Resources
---

# User Controls & Safety — Project Resources

## Overview

This page provides centralized access to
the design documentation, electronic design
files, manufacturing files, firmware,
component information, and verification
resources for the User Controls & Safety
subsystem.

## 1. Design Version Summary

| Design Item | Version |
| --- | --- |
| Microcontroller | PIC18F57Q43 Curiosity Nano |
| Schematic | Revision C |
| PCB | Revision A.1 |
| Firmware | Revision B |
| Proposed Future Design | Hardware Version 2.0 |
| ECAD Software | KiCad 10.0 |
| MPLAB X IDE | v6.35 |
| XC8 Compiler | v4.00 |
| Code Configuration | MCC Melody |

## 2. Block Diagram and Component Selection

- [Individual Block Diagram](../01-Block-Diagram/Block-Diagram.md)
- [Block Diagram Image](../01-Block-Diagram/individual-block-diagram.png)
- [Block Diagram Source ZIP](../01-Block-Diagram/Individual_Block_Diagram_Source.zip)
- [Component Selection](../02-Component-Selection/Component-Selection.md)

## 3. Bill of Materials

- [BOM Documentation](../03-BOM/BOM.md)
- [Editable BOM Excel](../03-BOM/EGR304_BOM_RevC.xlsx)
- [BOM Image](../03-BOM/EGR304_BOM_RevC.png)

The BOM provides component specifications,
manufacturer information, reference pricing,
and supplier links.

## 4. Schematic Design

### Revision C

- [Schematic Documentation](../04-Schematic/schematic.md)
- [Schematic PDF](../04-Schematic/EGR304_User_Controls_Schematic_RevC.pdf)
- [Schematic PNG](../04-Schematic/Schematic_RevC.png)
- [KiCad Schematic Project ZIP](../04-Schematic/EGR304_User_Controls_Project_RevC.zip)

## 5. Power Budget

- [Power Budget Documentation](../05-Power-Budget/Power-Budget.md)
- [Preliminary Power Budget PDF](../05-Power-Budget/EGR304_Power_Budget_Preliminary.pdf)
- [Revised Power Budget Excel](../05-Power-Budget/EGR304_Power_Budget_RevC_ULN2003A.xlsx)
- [Thermal Analysis](../05-Power-Budget/thermalAnalysis.png)

## 6. MCC Configuration

- [MCC Configuration Documentation](../06-MCC-Configuration/index%20%281%29.md)

### Configuration Screenshots

| Configuration | Resource |
| --- | --- |
| System Clock | [Clock Settings](../06-MCC-Configuration/MCC_01_Clock.png) |
| Pin Assignment 1 | [Pin Manager](../06-MCC-Configuration/MCC_02_Pin_Assignment1.png) |
| Pin Assignment 2 | [GPIO Configuration](../06-MCC-Configuration/MCC_02_Pin_Assignment2.png) |
| ADC | [ADCC Configuration](../06-MCC-Configuration/MCC_03_ADC.png) |
| DAC | [DAC1 Configuration](../06-MCC-Configuration/MCC_03_DAC.png) |
| UART | [Final UART Configuration](../06-MCC-Configuration/MCC_UART_Final.png) |
| PWM Clock | [PWM1 Clock](../06-MCC-Configuration/MCC_05_PWM1.png) |
| PWM Frequency | [PWM1 Configuration](../06-MCC-Configuration/MCC_05_PWM2.png) |
| Build Verification | [Successful Build](../06-MCC-Configuration/MCC_06_Build_Success.png) |

## 7. PCB Design and Manufacturing

### PCB Revision A.1

- [PCB Design Documentation](../07-PCB-Design/index.md)
- [Complete KiCad PCB Project ZIP](../07-PCB-Design/EGR304_I_SSD_1109_RevA1.zip)
- [Gerber and NC Drill ZIP](../07-PCB-Design/EGR304_User_Controls_RevA1_Gerber.zip)

### PCB Layout

- [Front Copper Layout PDF](../07-PCB-Design/EGR304_I_SSDTop_RevA1_F_Cu.pdf)
- [Back Copper Layout PDF](../07-PCB-Design/EGR304_I_SSDBottom_RevA1_B_Cu.pdf)
- [Top 3D View](../07-PCB-Design/PCB_3D_Top_RevA1.png)
- [Bottom 3D View](../07-PCB-Design/PCB_3D_Bottom_RevA1.png)

### Manufacturing Verification

- [KiCad DRC Results](../07-PCB-Design/PCB_DRC_RevA1.png)
- [JLCPCB DFM Results](../07-PCB-Design/PCB_DFM_RevA1.png)
- [JLCPCB 3D Inspection](../07-PCB-Design/PCB_DFM_3D_RevA1.png)

### Physical PCB Photographs

| Photograph | Resource |
| --- | --- |
| Unpopulated PCB Top | [View Image](../07-PCB-Design/PCB_Raw_Top.jpeg) |
| Unpopulated PCB Bottom | [View Image](../07-PCB-Design/PCB_Raw_Bottom.jpeg) |
| Assembled PCB Top | [View Image](../07-PCB-Design/PCB_Assembled_Top.jpeg) |
| Assembled PCB Bottom | [View Image](../07-PCB-Design/PCB_Assembled_Bottom.jpeg) |

## 8. Microcontroller Firmware

- [Microcontroller Code Documentation](../08%20Microcontroller%20Code/index.md)

### Firmware Development Files

| Program | Resource |
| --- | --- |
| Program 1 | [Hardware Test](../08%20Microcontroller%20Code/hardware_test.c) |
| Program 2 | [Team Communication Test](../08%20Microcontroller%20Code/team_communication_test.c) |
| Program 3 | [Initial System Verification](../08%20Microcontroller%20Code/system_verification.c) |
| Program 3 Rev B | [Final Application Firmware](../08%20Microcontroller%20Code/Team107_Checkoff_RevB.c) |

### Complete MPLAB X Project

**[Download Final MPLAB X Project ZIP](../08%20Microcontroller%20Code/Team107_UserControls_Final.zip)**

The complete project includes the final
application firmware, MCC-generated drivers,
project configuration files, and build outputs.

## 9. Hardware Version 2.0

Hardware Version 2.0 is a proposed future
design that incorporates an improved H-bridge
buzzer driver, solder jumper, and power
regulation circuit.

- [Hardware Version 2.0 Documentation](../09-Hardware-V2/index.md)
- [Hardware Version 2.0 Schematic PNG](../09-Hardware-V2/Schematic_V2.png)
- [Hardware Version 2.0 Schematic PDF](../09-Hardware-V2/Schematic_V2.pdf)
- [Hardware Version 2.0 KiCad Project ZIP](../09-Hardware-V2/EGR304_Hardware_V2_Final.zip)

This proposed design has not yet been
manufactured or physically verified.

## 10. Component Datasheets

| Component | Datasheet |
| --- | --- |
| PIC18F57Q43 Curiosity Nano | [Microchip Hardware User Guide](https://ww1.microchip.com/downloads/en/DeviceDoc/PIC18F57Q43-Curiosity-Nano-HW-UserGuide-DS40002186B.pdf) |
| L7805CV | [STMicroelectronics L78 Series](https://www.st.com/resource/en/datasheet/l78.pdf) |
| ULN2003A | [Texas Instruments Datasheet](https://www.ti.com/lit/ds/symlink/uln2003a.pdf) |
| CPT-1407-5TH | [Same Sky Datasheet](https://www.sameskydevices.com/product/resource/cpt-1407-5th.pdf) |
| PTV09 Potentiometer | [Bourns Datasheet](https://www.bourns.com/docs/product-datasheets/PTV09.pdf) |
| DRV8838 (Hardware V2.0) | [Texas Instruments Datasheet](https://www.ti.com/lit/ds/symlink/drv8838.pdf) |

## 11. Development Tools and References

- [KiCad](https://www.kicad.org/)
- [MPLAB X IDE](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide)
- [MPLAB Code Configurator](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator)
- [JLCPCB](https://jlcpcb.com/)
- [DigiKey](https://www.digikey.com/)
- [EGR 304 Course Website](https://embedded-systems-design.bitbucket.io/304/)
- [Team 107 Project Website](https://egr304-2026-f-107.github.io/EGR304-2026-F-107.github.io/)

## Conclusion

These resources provide the documentation
required to review, reproduce, troubleshoot,
and further develop the User Controls &
Safety subsystem.

The original hardware implementation and
the proposed Hardware Version 2.0 design
are documented separately to maintain
design traceability.
