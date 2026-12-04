
---
title: Power Budget
---

# User Controls & Safety — Power Budget

## Overview

The power budget evaluates the electrical power
requirements of the User Controls & Safety subsystem
based on Schematic Revision C and PCB Revision A.1.

The subsystem uses two separate power rails:

- USB power for the PIC18F57Q43 Curiosity Nano
  and associated control circuitry.
- An external 9 V DC supply regulated to 5 V
  through the L7805CV for the buzzer circuit.

Both power circuits share a common ground,
while their positive supply rails remain separate.

## 1. Power Distribution

| Power Rail | Voltage | Main Loads |
| --- | --- | --- |
| USB | 5 V | Microcontroller, LEDs, potentiometer, GPIO, ADC, DAC |
| External Input | 9 V | L7805CV voltage regulator |
| External Regulated Output | 5 V | Buzzer load circuit |

## 2. Power Budget Calculations

### Component and Power Rail Analysis

![Power Budget Page 1](budgetPg1.png)

### USB Power Rail

![Power Budget Page 2](budgetPg2.png)

The revised design uses 1 kOhm LED
current-limiting resistors.

Assuming an LED forward voltage of 2 V:

$$
I_{LED}=\frac{5-2}{1000}=3\text{ mA}
$$

For three simultaneously active LEDs:

$$
I_{LED,total}\approx9\text{ mA}
$$

The 10 kOhm speed-control potentiometer
has an estimated current consumption of:

$$
I_{POT}=\frac{5}{10000}=0.5\text{ mA}
$$

The complete USB power budget also includes
the microcontroller development board,
GPIO loads, pull-up resistors, driver input
current, and connected interface loads.

### External Power Source

![Power Budget Page 3](budgetPg3.png)

The external power circuit uses the L7805CV
to regulate the nominal 9 V DC input to 5 V.

The selected CPT-1407-5TH passive piezoelectric
buzzer has a specified current rating of
5 mA under its rated drive conditions.

Actual supply current depends on the PWM
waveform, duty cycle, and driver circuit.

### Current Safety Margin

A 25% current design margin is applied
to the estimated load current.

$$
I_{design}=1.25I_{estimated}
$$

The safety margin provides additional capacity
for load variations and component tolerances.

## 3. Thermal Analysis

![Thermal Analysis](thermalAnalysis.png)

The L7805CV regulator power dissipation
can be estimated using:

$$
P_D=(V_{IN}-V_{OUT})I_{OUT}+V_{IN}I_Q
$$

where:

- VIN = regulator input voltage
- VOUT = regulated output voltage
- IOUT = output load current
- IQ = regulator quiescent current

For a nominal 9 V input, 5 V output,
an illustrative 5 mA load with a 25%
design margin, and 8 mA quiescent current:

$$
I_{OUT}=1.25(5)=6.25\text{ mA}
$$

$$
P_D=(9-5)(0.00625)+9(0.008)
$$

$$
P_D=0.097\text{ W}
$$

This example indicates relatively low regulator
power dissipation under the assumed loading.

Actual thermal performance depends on the
connected load and operating conditions.

## 4. Hardware Verification and Limitations

The buzzer circuit was successfully operated
during hardware testing.

Subsequent physical damage to the JP1
connector affected the reliability of the
buzzer control signal connection.

The connector damage is a mechanical
hardware limitation and does not establish
a power supply failure.

The L7805CV datasheet specifies a minimum
load current of 5 mA for regulation.

Since the revised design does not include
a dedicated preload resistor, the regulated
output should also be evaluated when the
buzzer is inactive.

The calculations presented here are design
estimates rather than measured current
or temperature results.

## 5. Conclusions

The subsystem uses separate USB and external
power rails to support the microcontroller,
user interface, and audible warning circuit.

The estimated loads indicate relatively
low power consumption.

The L7805CV is suitable in principle for
the nominal 9 V to 5 V conversion, subject
to minimum-load and thermal requirements.

A 25% current design margin is included
to account for expected load variations.

Future improvements include verification
of idle-state voltage regulation, measured
power consumption, and improved mechanical
protection of the buzzer connector.

## Resources

The following files document the original
power budget calculations and revised
component selections.

- [Preliminary Power Budget PDF](EGR304_Power_Budget_Preliminary.pdf)
- [Revised Power Budget Excel](EGR304_Power_Budget_RevC_ULN2003A.xlsx)
- [L7805CV Datasheet](https://www.st.com/resource/en/datasheet/l78.pdf)
- [CPT-1407-5TH Datasheet](https://www.sameskydevices.com/product/resource/cpt-1407-5th.pdf)

The original calculation images are retained
as design references. The revised calculations
and limitations are documented on this page.

