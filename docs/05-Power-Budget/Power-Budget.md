
---
title: Power Budget
---

# User Controls & Safety — Power Budget

## Overview

This power budget evaluates the electrical
power requirements of the User Controls
& Safety subsystem based on Schematic
Revision C and PCB Revision A.1.

The subsystem uses two separate positive
supply rails with a common ground.

USB power supplies the Curiosity Nano
and associated control circuitry.

An external 9 V DC supply is regulated
to 5 V through the L7805CV for the
buzzer circuit.

All calculations are design estimates
rather than measured electrical results.

## 1. Power Distribution

| Power Rail | Nominal Voltage | Main Loads |
| --- | --- | --- |
| USB Input | 5 V | Curiosity Nano development board |
| Nano Target (VTG) | 3.3 V or 5 V scenario | MCU and user-control circuitry |
| External Input | 9 V | L7805CV regulator |
| External Regulated Output | 5 V | Buzzer circuit |

The USB input voltage and Nano target
voltage must be distinguished.

The revised power budget evaluates both
3.3 V and 5 V target-voltage scenarios
because the actual target voltage has
not been recorded in the individual
measurement documentation.

## 2. Design Inputs

![Power Budget Design Inputs](budgetPg1.png)

*Figure 1. Design parameters and assumptions.*

| Parameter | Value |
| --- | --- |
| Microcontroller | PIC18F57Q43 |
| System Clock | 64 MHz |
| LED Resistance | 1 kOhm |
| LED Forward Voltage | 2 V (assumed) |
| LED Quantity | 3 |
| Potentiometer | 10 kOhm |
| Buzzer | CPT-1407-5TH |
| Buzzer Driver | ULN2003A |
| Voltage Regulator | L7805CV |
| Current Design Margin | 25% |

The original 330-ohm LED resistance
assumption has been replaced with
the implemented 1 kOhm design value.

The previously considered 910-ohm
preload resistor is not installed
on PCB Revision A.1 and is excluded
from the final calculations.

## 3. Nano Target Power Budget

![Nano Target Power Budget](budgetPg2.png)

*Figure 2. Estimated target-rail loads
under two voltage scenarios.*

### LED Current

The estimated LED current is:

$$
I_{LED}=\frac{V_{TG}-V_F}{R_{LED}}
$$

For a nominal 3.3 V target voltage:

$$
I_{LED}=\frac{3.3-2}{1000}
=1.3\text{ mA}
$$

For a nominal 5 V target voltage:

$$
I_{LED}=\frac{5-2}{1000}
=3\text{ mA}
$$

### Potentiometer Current

$$
I_{POT}=\frac{V_{TG}}{10000}
$$

The estimated potentiometer current
is 0.33 mA at 3.3 V and 0.5 mA at 5 V.

### Target-Rail Current Summary

| Load | 3.3 V VTG | 5 V VTG |
| --- | --- | --- |
| PIC Current Estimate | 20 mA | 20 mA |
| Three LEDs | 3.9 mA | 9 mA |
| Potentiometer | 0.33 mA | 0.5 mA |
| ULN2003A Input Allowance | 2 mA | 2 mA |
| Estimated Subtotal | 26.23 mA | 31.50 mA |
| With 25% Margin | 32.79 mA | 39.38 mA |

The PIC and ULN2003A current values
are provisional budget assumptions.

Additional pull-up, interface, and
debugger loads must be included when
their current requirements are established.

These values do not represent the
complete measured USB input current.

## 4. External 5 V Power Budget

![External Power Budget](budgetPg3.png)

*Figure 3. External regulated power
supply calculations.*

The external power circuit uses a
nominal 9 V DC supply and an L7805CV
linear voltage regulator.

The CPT-1407-5TH passive piezoelectric
buzzer has a reference current of
5 mA under its rated drive conditions.

The actual current depends on the
PWM waveform and driver circuit.

The illustrative output current,
including a 25% margin, is:

$$
I_{OUT}=5(1.25)=6.25\text{ mA}
$$

Assuming a regulator quiescent
current of 8 mA:

$$
I_{IN}=6.25+8
=14.25\text{ mA}
$$

| Parameter | Estimated Value |
| --- | --- |
| Input Voltage | 9 V |
| Output Voltage | 5 V |
| Buzzer Reference Current | 5 mA |
| Dedicated Preload Current | 0 mA |
| Output Design Current | 6.25 mA |
| Regulator Quiescent Current | 8 mA |
| Estimated Input Current | 14.25 mA |
| Estimated Input Power | 0.12825 W |
| Estimated Output Power | 0.03125 W |

These values are illustrative design
estimates and require physical
measurement for final confirmation.

## 5. Thermal Analysis

![L7805CV Thermal Analysis](thermalAnalysis.png)

*Figure 4. Estimated regulator
power dissipation.*

The regulator power dissipation
is estimated using:

$$
P_D=(V_{IN}-V_{OUT})I_{OUT}
+V_{IN}I_Q
$$

Substituting the design assumptions:

$$
P_D=(9-5)(0.00625)+9(0.008)
$$

$$
P_D=0.097\text{ W}
$$

| Parameter | Value |
| --- | --- |
| Load-Related Dissipation | 0.025 W |
| Quiescent Dissipation | 0.072 W |
| Total Estimated Dissipation | 0.097 W |

The estimated dissipation is relatively
low under the assumed loading conditions.

Actual junction temperature requires
the applicable thermal resistance,
mounting conditions, and ambient
temperature.

No measured temperature is reported.

## 6. DAC Voltage Considerations

The final Revision B firmware limits
the maximum DAC code to 163.

The ideal maximum DAC voltage is:

$$
V_{DAC,max}=\frac{163}{256}V_{REF}
$$

| DAC Reference | Ideal Maximum Output |
| --- | --- |
| 3.3 V | 2.101 V |
| 5 V | 3.184 V |

The actual DAC output depends on
the configured reference voltage
and connected electrical load.

The firmware voltage limit does
not provide digital level shifting.

## 7. Hardware Verification and Limitations

The original buzzer circuit successfully
operated during functional verification.

Subsequent accidental damage to JP1
affected the physical connection
of the buzzer control signal.

The regulator datasheet specifies
a minimum load current of 5 mA
for its regulation specifications.

PCB Revision A.1 does not include
a dedicated preload resistor.

Idle-state regulation, actual current
consumption, and regulator temperature
remain to be quantitatively verified.

## 8. Conclusion

The subsystem uses separate USB
and external regulated power domains.

A 25% current design margin is applied
to the estimated component loads.

The revised power budget accounts for
the implemented 1 kOhm LED resistors,
three status LEDs, and the original
ULN2003A buzzer driver.

Hardware Version 2.0 improvements
are documented separately and are
not included in this power budget.

## Resources

- [Final Power Budget Excel](EGR304_Power_Budget_RevC_ULN2003A.xlsx)
- [Preliminary Power Budget PDF — Historical Reference](EGR304_Power_Budget_Preliminary.pdf)
- [L7805CV Datasheet](https://www.st.com/resource/en/datasheet/l78.pdf)
- [ULN2003A Datasheet](https://www.ti.com/lit/ds/symlink/uln2003a.pdf)
- [CPT-1407-5TH Datasheet](https://www.sameskydevices.com/product/resource/cpt-1407-5th.pdf)
- [Schematic Revision C](../04-Schematic/schematic.md)
- [PCB Revision A.1](../07-PCB-Design/index.md)
