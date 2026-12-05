# PWM LED Brightness Control (`7_PWM_LED_POTENTIOMETER.ino`)

## Overview
Demonstrates Pulse Width Modulation (PWM) on Arduino by reading a potentiometer on analog pin `A0` and smoothly dimming an LED connected to PWM pin `D9`.

## Components Required
- 1× Arduino Uno / Nano
- 1× 10kΩ Potentiometer
- 1× LED + 1× 220Ω Resistor
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Potentiometer Outer Pins | `5V` and `GND` | — |
| Potentiometer Wiper (Middle) | `A0` | Reads `0–1023` |
| LED Anode (`+`) | `D9` (`~PWM`) | Connect via 220Ω resistor |
| LED Cathode (`-`) | `GND` | — |

## How It Works
1. `analogRead(POT_PIN)` reads a 10-bit value (`0–1023`).
2. `map(potValue, 0, 1023, 0, 255)` scales it to an 8-bit PWM duty cycle (`0–255`).
3. `analogWrite(LED_PIN, brightness)` adjusts LED brightness and prints values to Serial Monitor (`9600` baud).

## Expected Serial Output (`9600` baud)
```text
Pot: 512  Brightness: 127
```

