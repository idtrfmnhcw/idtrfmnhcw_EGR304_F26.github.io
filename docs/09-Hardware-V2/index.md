
---
title: Hardware V2.0
---

# User Controls & Safety — Hardware Version 2.0

## 1. Overview

Hardware Version 2.0 improves the original
User Controls & Safety subsystem based on
PCB Revision A.1 and the results obtained
during physical hardware verification.

The original subsystem successfully demonstrated
user control, emergency-stop monitoring,
speed adjustment, status indication, and
bidirectional team communication.

The proposed design focuses on improving
buzzer performance, connector reliability,
power regulation, and hardware durability.

## 2. Proposed Hardware V2.0 Schematic

![Hardware Version 2.0 Schematic](Schematic_V2.png)

*Figure 1. Complete proposed Hardware Version 2.0
schematic with the revised H-bridge buzzer driver
and power regulation circuit.*

The existing microcontroller, user controls,
status indicators, team interfaces, and test
points are retained.

- [Download Hardware V2.0 KiCad Project](EGR304_Hardware_V2_Final.zip)

## 3. H-Bridge Buzzer Driver

### Original Design

The original circuit used a ULN2003A
Darlington driver to provide single-ended
switching for the CPT-1407-5TH passive
piezoelectric buzzer.

The buzzer successfully operated during
hardware verification.

However, accidental physical damage to
the JP1 connector affected the reliability
of the buzzer control signal.

### Revised Design

Hardware Version 2.0 replaces the ULN2003A
with a DRV8838 integrated H-bridge driver.

The H-bridge provides differential voltage
across the two buzzer terminals.

| Parameter | Configuration |
| --- | --- |
| Driver | DRV8838 |
| Buzzer | CPT-1407-5TH |
| Bridge Supply | 5 V_EXT |
| Logic Supply | Nano VTG |
| PWM Frequency | 4 kHz |
| PWM Duty Cycle | Approximately 50% |
| Phase Control | RC4 |
| Enable Control | RC5 |
| Ideal Differential Voltage | 10 Vpp |

RC4 generates the PWM phase signal,
while RC5 controls the H-bridge enable input.

The two buzzer terminals are connected
to the H-bridge outputs rather than
directly to ground.

The ideal differential output voltage is:

$$
V_{BZ}=V_{OUT1}-V_{OUT2}
$$

$$
V_{PP}=5-(-5)=10\text{ V}
$$

The revised circuit provides twice the
ideal peak-to-peak voltage of the original
single-ended design.

Actual buzzer voltage, current, transient
behavior, and sound output require
hardware verification.

## 4. Connector Reliability Improvement

The original JP1 connector was damaged
by accidental physical impact during
hardware development.

The revised design replaces the removable
jumper header with a normally bridged
solder jumper.

JP1 is located in the H-bridge enable path
between RC5 and the DRV8838 enable input.

A 10 kOhm pull-down resistor maintains
the enable input LOW when the jumper
connection is open.

This prevents unintended bridge activation
when the enable connection is disconnected.

The revised design reduces connector
height and eliminates the removable
jumper shunt.

## 5. Power Regulation Improvement

The original L7805CV voltage regulator
is retained in Hardware Version 2.0.

A dedicated 820-ohm preload resistor
is added between +5V_EXT and GND.

This resistor provides an additional
continuous load to support voltage regulation
when the buzzer is inactive.

The estimated preload current is:

$$
I_R=\frac{5}{820}=6.10\text{ mA}
$$

The resistor power dissipation is:

$$
P_R=\frac{5^2}{820}=30.49\text{ mW}
$$

A 1/4 W resistor provides adequate
power-rating margin under the nominal
operating conditions.

Additional decoupling and bulk capacitors
are included near the H-bridge driver
to support supply voltage stability.

The existing power rail connections
are retained. Power sequencing and
possible GPIO back-powering must be
evaluated during future hardware testing.

## 6. Updated Component Selection

| Reference | Component | Function |
| --- | --- | --- |
| U3 | DRV8838 | Integrated H-bridge driver |
| JP1 | Bridged solder jumper | Enable signal connection |
| R11 | 820 Ohm | Regulator preload |
| R12 | 100 Ohm | Buzzer series current limiting |
| R13 | 10 kOhm | Enable pull-down |
| R14 | 100 kOhm | Phase pull-down |
| C8 | 100 nF | Logic supply decoupling |
| C9 | 100 nF | Bridge supply decoupling |
| C10 | 10 uF | Local bulk capacitance |

The original ULN2003A-specific resistors
R6, R7, and R10 are removed.

## 7. Required Firmware Changes

Hardware Version 2.0 requires an additional
GPIO output for H-bridge enable control.

| PIC Pin | Signal | Function |
| --- | --- | --- |
| RC4 | BUZZER_PHASE | 4 kHz PWM phase control |
| RC5 | BUZZER_GATE_CMD | H-bridge enable control |

RC5 must be initialized LOW to prevent
unintended buzzer activation during startup.

During warning conditions, the firmware
must establish the PWM phase signal
before enabling the H-bridge.

When the warning condition ends, the
H-bridge must be disabled before the
PWM signal is stopped.

The existing team communication signals
and microcontroller interface assignments
are retained.

These firmware changes are proposed for
Hardware Version 2.0 and are not included
in the original Revision B firmware.

## 8. Hardware Comparison

| Design Item | Version 1.0 | Version 2.0 |
| --- | --- | --- |
| Buzzer Driver | ULN2003A | DRV8838 |
| Driving Method | Single-ended | Differential H-bridge |
| Ideal Buzzer Voltage | 5 Vpp | 10 Vpp |
| Buzzer Control | RC4 | RC4 and RC5 |
| JP1 | Removable header | Bridged solder jumper |
| Regulator Preload | Not included | 820 Ohm |
| Driver Decoupling | Original circuit | Additional local capacitors |
| Team Interface | J2 | Retained |
| Test Points | TP1-TP8 | Retained |

## 9. Additional Future Improvements

Future hardware revisions should also evaluate:

- Protective PCB enclosure.
- Improved connector placement.
- Cable strain relief.
- Independent hardware emergency-stop control.
- Electrical interface compatibility.
- Power sequencing and voltage verification.

The independent hardware shutdown mechanism
requires additional coordination with
the motor-control subsystems.

## 10. Conclusion

Hardware Version 2.0 builds upon the
successful functional verification of
the original User Controls & Safety subsystem.

The revised H-bridge driver provides
differential buzzer operation, while
the solder jumper improves mechanical
reliability.

The additional preload resistor and
decoupling capacitors are intended to
improve power regulation and stability.

The existing user-control functions,
team interfaces, and test points are
retained.

Hardware Version 2.0 is a proposed
schematic-level design and has not yet
been manufactured or physically verified.

## Resources

- [Download Hardware V2.0 KiCad Project](EGR304_Hardware_V2_Final.zip)
- [DRV8838 Datasheet](https://www.ti.com/lit/ds/symlink/drv8838.pdf)
- [CPT-1407-5TH Datasheet](https://www.sameskydevices.com/product/resource/cpt-1407-5th.pdf)
- [L7805CV Datasheet](https://www.st.com/resource/en/datasheet/l78.pdf)
- [Original Schematic](../04-Schematic/schematic.md)
- [Original PCB Design](../07-PCB-Design/index.md)
- [Microcontroller Code](../08%20Microcontroller%20Code/index.md)
- [Download Hardware V2.0 Schematic PDF](Schematic_V2.pdf)
