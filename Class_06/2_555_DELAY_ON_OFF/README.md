# 555 Timer Auto On/Off Delay Circuit

## Overview
A hardware-only electronics project using the **NE555 Timer IC** to create an adjustable automatic ON/OFF delay timer—useful for staircase lights, corridor lamps, or delayed relay switching without a microcontroller.

## Reference Circuit
- **Reference Link:** See [`LINK.txt`](LINK.txt) — https://elonics.org/adjustable-auto-on-off-delay-timer-circuit-using-555/

## Learning Objectives
- Learn how RC charging/discharging delays trigger switching in a 555 timer circuit.
- Adjust timing intervals using a potentiometer and capacitor network.

## Components Required
- 1× NE555 Timer IC
- 1× Potentiometer (timing adjustment)
- Timing capacitor(s) & resistors
- 1× Output LED + current-limiting resistor (or relay driver stage)
- Pushbutton / trigger switch
- Breadboard, jumper wires, and 5V–12V DC power supply

## How It Works
1. When triggered, the timing capacitor charges or discharges through the potentiometer.
2. While the capacitor voltage crosses the NE555 internal comparator thresholds ($\frac{1}{3} V_{CC}$ and $\frac{2}{3} V_{CC}$), the output at Pin 3 switches state after the configured delay.
3. Adjusting the potentiometer scales the delay duration smoothly.

## Troubleshooting
- **No delay / instant switch:** Verify capacitor value and ensure the potentiometer wiper is properly wired into the RC network.
- **Output never turns off:** Check `TRIG` (Pin 2) and `THRES` (Pin 6) connections against the reference schematic in [`LINK.txt`](LINK.txt).

