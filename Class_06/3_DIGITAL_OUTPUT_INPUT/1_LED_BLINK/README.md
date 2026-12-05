# LED Blink (`1_LED_BLINK.ino`)

## Overview
The classic "Hello, World!" of Arduino: blinks an LED connected to digital Pin 13 (as well as the Arduino Uno's built-in `L` LED) on for 1 second and off for 1 second.

## Components Required
- 1× Arduino Uno / Nano
- 1× LED
- 1× 220Ω Resistor
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| LED Anode (`+`) | `D13` | Connect via 220Ω resistor |
| LED Cathode (`-`) | `GND` | Short leg / flat edge |

## How It Works
1. `setup()` configures `LED` (`13`) as `OUTPUT`.
2. `loop()` writes `HIGH` (5V) for `1000 ms`, then `LOW` (0V) for `1000 ms`, repeating indefinitely.

## Setup & Upload
1. Open `1_LED_BLINK.ino` in Arduino IDE.
2. Select **Tools → Board → Arduino Uno** and your COM/USB port.
3. Click **Upload** and observe the LED blinking every second.

