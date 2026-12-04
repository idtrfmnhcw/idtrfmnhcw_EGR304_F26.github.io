
# PCB Design — Revision A.1

**Student:** Dun Yue Yang  
**Course:** EGR 304 — Embedded Systems Design  
**Design:** User Controls and Safety Subsystem  
**Current Revision:** A.1  
**Updated:** December 4, 2026  
**Status:** PCB Fabricated, Assembled, and Functionally Tested

---


## 1. Design Overview

This PCB was designed using KiCad 10.0 for the EGR 304 Embedded Systems Design project.

The design integrates a PIC18F57Q43 Curiosity Nano with supporting circuitry for power regulation, user controls, status indicators, buzzer control, and team communication.

The major functional sections include:

- **Power Supply:** DC barrel jack, fuse, L7805 voltage regulator, and filtering capacitors.
- **User Controls:** Emergency stop, start/pause buttons, and speed-adjustment potentiometer.
- **Status Indicators:** Green, red, and debugging LEDs.
- **Buzzer Driver:** ULN2003A driver circuit.
- **Team Interface:** Digital and analog control signals through J2.
- **UART Debugging:** USB CDC monitoring through the Curiosity Nano.
- **Debugging:** Dedicated test points for circuit verification.

---

## 2. PCB Layout

The PCB uses a two-layer design:

- **F.Cu:** Signal and power routing.
- **B.Cu:** Signal routing and GND copper zone.

The component placement and routing are organized according to the major functional sections of the circuit.

### Front Copper Layer (F.Cu)

![PCB Front Copper Layout](PCB_Top_RevA1.png)

[Download Front Copper Layout PDF](EGR304_I_SSDTop_RevA1_F_Cu.pdf)

### Back Copper Layer (B.Cu)

![PCB Back Copper Layout](PCB_Bottom_RevA1.png)

[Download Back Copper Layout PDF](EGR304_I_SSDBottom_RevA1_B_Cu.pdf)

A GND copper zone is implemented on the back copper layer.

---

## 3. PCB 3D Visualization

The KiCad 3D Viewer was used to inspect component placement, board geometry, and the overall mechanical arrangement.

### Top 3D View

![PCB Top 3D View](PCB_3D_Top_RevA1.png)

### Bottom 3D View

![PCB Bottom 3D View](PCB_3D_Bottom_RevA1.png)

---

## 4. Test Points

Test points are included to support debugging and verification of important power and control signals.

| Test Point | Net Name | Purpose |
|---|---|---|
| TP1 | VIN_FUSED | Fused input voltage |
| TP2 | +5V_EXT | Regulated 5V output |
| TP3 | GND | Ground reference |
| TP4 | GND | Ground reference |
| TP5 | START_PAUSE | Start/Pause control signal |
| TP6 | POT_ADC | Potentiometer ADC input |
| TP7 | GRIP_FORCE | Grip-force feedback signal |
| TP8 | SPEED_SET | Speed-setting DAC output |

TP7 was added in Revision A.1 to provide an additional measurement point for the GRIP_FORCE signal.

---

## 5. Design Verification

The following verification steps were completed after updating the PCB layout.

| Verification | Result |
|---|---|
| PCB Routing | Completed |
| B.Cu Ground Copper Zone | Completed |
| Design Rules Check (DRC) | 0 violations |
| Unconnected Items | 0 |
| PCB and Schematic Parity | Passed |
| 3D Model Inspection | Completed |

### Design Rules Check

![PCB DRC Results](PCB_DRC_RevA1.png)

The updated PCB layout passed the KiCad Design Rules Check with zero violations and zero unconnected items.

---

## 6. Design Files

The updated KiCad project is available below.

**[Download KiCad PCB Design — Revision A.1](EGR304_I_SSD_1109_RevA1.zip)**

### PCB Layout Documents

- [Front Copper Layout PDF — Revision A.1](EGR304_I_SSDTop_RevA1_F_Cu.pdf)
- [Back Copper Layout PDF — Revision A.1](EGR304_I_SSDBottom_RevA1_B_Cu.pdf)

---

## 7. Revision History

| Revision | Date | Description |
|---|---|---|
| A | November 6, 2026 | Initial completed PCB layout |
| A.1 | November 9, 2026 | Added TP7 for GRIP_FORCE and updated PCB documentation |


---

## 8. PCB Manufacturing Files

### Gerber and NC Drill Files

The Gerber and NC Drill files for PCB Revision A.1
have been generated using KiCad 10.0.

The manufacturing package includes:
- Top and bottom copper layers
- Top and bottom solder mask layers
- Top and bottom silkscreen layers
- PCB board outline
- Plated and non-plated drill files

[Download Gerber and NC Drill ZIP](EGR304_User_Controls_RevA1_Gerber.zip)

**Status:** PCB manufacturing completed.

The Gerber and NC Drill files are retained as the manufacturing reference for PCB Revision A.1.

The fabricated PCB has been assembled and used
for individual subsystem hardware and firmware testing.

The Gerber and NC Drill files are retained as
the manufacturing reference for PCB Revision A.1.


---

## 9. JLCPCB DFM Verification

### DFM Check Results

The PCB manufacturing files were uploaded to
JLCDFM for manufacturability analysis.

The initial DFM check identified silkscreen-related
issues, including silkscreen-to-pad clearance
and silkscreen line width.

These issues remain under review.

![JLCDFM Results](PCB_DFM_RevA1.png)

### PCB 3D Inspection

The PCB was inspected using the JLCDFM 3D Viewer.

![JLCDFM 3D View](PCB_DFM_3D_RevA1.png)



### Manufacturing Status

| Manufacturing Item | Status |
| --- | --- |
| PCB Design | Completed |
| KiCad Design Rules Check | Completed |
| Gerber and NC Drill Files | Generated |
| Initial JLCPCB DFM Analysis | Completed |
| PCB Manufacturing | Completed |
| Component Assembly | Completed |
| Individual Hardware Testing | Passed |
| Firmware Execution | Passed |
| UART Monitoring | Passed |
| Team Communication | Passed |

The PCB was successfully manufactured and assembled.

The initial DFM analysis identified silkscreen-related
warnings. These results are retained as part of
the manufacturing documentation.

The assembled PCB was subsequently used for
hardware testing and firmware verification.


---



---

## 10. Physical PCB Assembly

The fabricated PCB integrates the PIC18F57Q43 Curiosity Nano with the power regulation circuit, user controls, status indicators, buzzer driver, and team communication interfaces.

The physical assembly process includes component placement, polarity verification, soldering, and inspection of electrical connections.


### Fabricated PCB Before Assembly

![Raw PCB Top View](PCB_Raw_Top.jpeg)

*Figure: Top view of the fabricated PCB
before component installation.*

![Raw PCB Bottom View](PCB_Raw_Bottom.jpeg)

*Figure: Bottom view of the fabricated PCB
before soldering and assembly.*


### Assembled PCB — Top View

![Assembled PCB Top View](PCB_Assembled_Top.jpeg)

*Figure: Top view of the fabricated PCB showing the installed components and subsystem interfaces.*

### Assembled PCB — Bottom View

![Assembled PCB Bottom View](PCB_Assembled_Bottom.jpeg)

*Figure: Bottom view of the fabricated PCB showing through-hole solder joints and electrical connections.*



---

## 11. Power Supply Verification

The power supply verification evaluates the
external DC input, fuse protection, regulated
5 V output, and common ground connections.

TP4 is designated as the measurement ground
reference.

### Power Verification Results

| Test | Measurement Points | Expected Result | Measured Result |
| --- | --- | --- | --- |
| Fused Input Voltage | TP1 - TP4 | Nominal 9 V DC | Not recorded |
| Regulated Output | TP2 - TP4 | Approximately 5 V | Not recorded |
| Ground Continuity | TP3 - TP4 | Electrical continuity | Not recorded |
| Supply Short Check | TP2 - TP4 | No unintended short | Not recorded |
| Team Connector Ground | J2 GND - TP4 | Electrical continuity | Not recorded |
| Nano Target Voltage | VTG - GND | Approximately 5 V | Not recorded |

Firmware execution and buzzer operation were
demonstrated during subsystem testing.

However, successful operation does not replace
quantitative voltage and current measurements.

Continuity and resistance measurements must
be performed with the USB and external power
supplies disconnected.



---


## 12. Subsystem Functional Verification

The User Controls & Safety subsystem successfully
passed individual functional verification and
demonstrated communication with the other
robotic subsystems.

### Emergency Stop and Safety Control

| Test | Expected Result | Status |
| --- | --- | --- |
| Normal E-Stop Condition | E_STOP = 0 | Pass |
| Triggered E-Stop Condition | E_STOP = 1 | Pass |
| Safety Output | SAFE_OK disabled during E-Stop | Pass |
| Run Request | RUN_REQ disabled during E-Stop | Pass |
| Restart Prevention | New Start command required | Pass |

The emergency-stop function successfully
monitors stop requests and updates the
safety and operating states.

This function provides firmware-based
safety monitoring rather than an independent
safety-rated hardware shutdown mechanism.

### Start/Pause Control

| Test | Expected Result | Status |
| --- | --- | --- |
| SW2 Released | GPIO HIGH | Pass |
| SW2 Pressed | GPIO LOW | Pass |
| Start Command | RUN_REQ enabled when safe | Pass |
| Pause Command | RUN_REQ disabled | Pass |
| Run-State Control | Correct operating-state transition | Pass |

The Start/Pause control successfully updates
the requested operating state through the
application firmware.

### Speed Adjustment and Analog Verification

| Test Point | Signal | Expected Result | Status |
| --- | --- | --- | --- |
| TP6 | POT_ADC | Adjustable analog input | Pass |
| TP7 | GRIP_FORCE | Analog feedback reception | Pass |
| TP8 | SPEED_SET | Adjustable analog output | Pass |

The subsystem successfully reads the
potentiometer input, processes grip-force
feedback, and generates an adjustable
analog speed command.

The DAC output is software-limited to a
calculated maximum of approximately 3.184 V
with a nominal 5 V reference.

### Status Indicator Verification

| Component | Function | Status |
| --- | --- | --- |
| D1 | Green operating-status LED | Pass |
| D2 | Red warning-status LED | Pass |
| D3 | Debug indicator LED | Pass |

The LEDs successfully provide visual feedback
for operating, warning, and debugging states.

### Buzzer Verification

| Test | Result |
| --- | --- |
| PWM Configuration | 4 kHz |
| Buzzer Audible Output | Pass |
| ULN2003A Driver Operation | Pass |
| JP1 Physical Connection | Subsequently damaged |

The buzzer circuit successfully generated
audible warnings during functional testing.

However, the JP1 connector pin was subsequently
damaged by accidental physical impact,
affecting connection reliability.

This limitation is associated with mechanical
connector damage rather than a demonstrated
failure of the original buzzer circuit design.

### Team Communication Verification

The subsystem successfully transmitted and
received digital and analog signals through
the J2 team communication interface.

All signal directions are defined relative
to the User Controls & Safety subsystem.

| Signal | PIC Pin | Direction | Status |
| --- | --- | --- | --- |
| SAFE_OK | RD0 | Output | Pass |
| RUN_REQ | RD1 | Output | Pass |
| GRIP_CMD | RD2 | Input | Pass |
| OBJ_HELD | RD3 | Input | Pass |
| ARM_IN_POS | RD4 | Input | Pass |
| SPEED_SET | RA2 | Analog Output | Pass |
| GRIP_FORCE | RA1 | Analog Input | Pass |
| GND | GND | Common Reference | Pass |

The communication interface successfully
exchanges operating commands, safety status,
speed references, and feedback information
with the other robotic subsystems.

### UART Verification

UART1 communication was successfully
demonstrated through the Curiosity Nano
USB CDC interface using PuTTY.

The diagnostic output provides real-time
monitoring of operating states, ADC readings,
DAC values, team communication signals,
and firmware events.

### Functional Verification Summary

| Functional Block | Result |
| --- | --- |
| Emergency Stop | Pass |
| Start/Pause Control | Pass |
| Speed Adjustment | Pass |
| ADC and DAC Functions | Pass |
| Status Indicators | Pass |
| Buzzer Operation | Pass before JP1 damage |
| Team Signal Transmission | Pass |
| Team Signal Reception | Pass |
| UART Monitoring | Pass |

The functional verification demonstrated
successful operation of the User Controls
& Safety subsystem and its ability to
exchange signals with the other robotic
subsystems.





### Physical Assembly Inspection

The following items are inspected during the hardware assembly process:

- Component placement and orientation
- LED and capacitor polarity
- L7805 voltage regulator orientation
- ULN2003A driver orientation
- Curiosity Nano alignment
- Connector installation
- Solder joint quality
- Possible solder bridges and electrical shorts
- Student identification on the PCB


### Revision A.1 Changes

- Added TP7 to the GRIP_FORCE signal.
- Updated the PCB layout and routing documentation.
- Regenerated the PCB layout PDFs and images.
- Retained the B.Cu ground copper zone.
- Maintained F.Cu as the primary signal and power routing layer.
- Repeated design verification after the modification.

---


---


## Current Status and Future Improvements

PCB Revision A.1 has successfully completed
design, manufacturing, assembly, and
subsystem functional verification.

The subsystem successfully demonstrated
user control, emergency-stop monitoring,
speed adjustment, status indication,
UART monitoring, and bidirectional
team communication.

The primary remaining hardware limitation
is the physical damage to the JP1 connector.

### Future Improvements

- Improve mechanical protection of JP1.
- Use lower-profile and more robust connectors.
- Improve connector placement and accessibility.
- Evaluate an independent hardware stop circuit.
- Record additional quantitative electrical measurements.
- Improve PCB maintainability and durability.

These improvements provide the basis for
the proposed Hardware Version 2.0 design.

## Conclusion

The User Controls & Safety subsystem
successfully passed functional verification
and demonstrated the transmission and
reception of team communication signals.

The PCB and application firmware provide
a functional platform for user interaction,
safety monitoring, and coordinated
robotic operation.


## Related Documentation

- [Individual Block Diagram](../01-Block-Diagram/)
- [Schematic](../04-Schematic/schematic.md)
- [MCC Configuration](../06-MCC-Configuration/index%20%281%29.md)
- [Team 107 Project Website](https://egr304-2026-f-107.github.io/EGR304-2026-F-107.github.io/)




