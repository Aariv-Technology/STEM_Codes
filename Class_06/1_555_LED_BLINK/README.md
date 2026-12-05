# 555 Timer LED Blink (Astable Multivibrator)

## Overview
A hardware-only electronics project using the classic **NE555 Timer IC** wired in **astable mode** to blink an LED continuously at an adjustable rate without any microcontroller or code.

## Reference Circuit
- **Reference Link:** See [`LINK.txt`](LINK.txt) — https://elonics.org/adjustable-led-flasher-using-555-timer/

## Learning Objectives
- Understand how the NE555 Timer IC works in astable (free-running oscillator) mode.
- Learn how RC charging/discharging cycles ($R_1$, $R_2$/Potentiometer, $C_1$) control blink frequency.

## Components Required
- 1× NE555 Timer IC
- 1× LED (any color)
- 1× Potentiometer (e.g., 10kΩ–100kΩ) for adjustable flash speed
- Fixed resistors (current-limiting resistor for LED + timing resistor)
- 1× Electrolytic capacitor (e.g., 10µF–100µF)
- Breadboard, jumper wires, and 5V–9V DC power supply

## Pin Overview (NE555 DIP-8)
| Pin | Name | Role in Astable Mode |
| :---: | :--- | :--- |
| 1 | GND | Ground (0V) |
| 2 | TRIG | Connected to Pin 6 (Threshold) & timing capacitor |
| 3 | OUT | Drives the LED through a current-limiting resistor |
| 4 | RESET | Tied to VCC (+5V/+9V) to stay active |
| 5 | CTRL | Optional 0.01µF decoupling capacitor to GND |
| 6 | THRES | Monitors capacitor upper voltage threshold ($\frac{2}{3} V_{CC}$) |
| 7 | DISCH | Discharges timing capacitor through timing resistor/pot |
| 8 | VCC | Power supply (+5V to +9V DC) |

## How It Works
1. When power is applied, the capacitor charges through the timing resistors/potentiometer toward $\frac{2}{3} V_{CC}$, keeping Pin 3 (`OUT`) HIGH (LED ON).
2. Once the capacitor reaches $\frac{2}{3} V_{CC}$, Pin 7 (`DISCH`) opens a path to GND and Pin 3 goes LOW (LED OFF).
3. When the capacitor discharges down to $\frac{1}{3} V_{CC}$, Pin 2 (`TRIG`) triggers the next cycle and the LED turns back ON.
4. Turning the potentiometer changes the RC time constant, speeding up or slowing down the blink rate.

## Troubleshooting
- **LED stays solid ON or OFF:** Check Pins 2 and 6 are bridged together, Pin 4 (`RESET`) is tied to `VCC`, and capacitor polarity (`+` toward Pin 6, `-` to GND) is correct.
- **LED burned out:** Always include a 220Ω–470Ω series resistor with the LED on Pin 3.

