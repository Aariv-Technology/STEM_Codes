# Automatic Door Opener (`4_AUTOMATIC_DOOR_OPENER.ino`)

## Overview
Detects a person approaching within `20 cm` using an **HC-SR04** ultrasonic sensor, swings a servo-actuated door open (`90°`), holds it open for `3 seconds`, and closes it (`0°`).

## Components Required
- 1× Arduino Uno / Nano
- 1× HC-SR04 Ultrasonic Sensor
- 1× SG90 / MG90S Servo Motor
- Jumper wires

## Wiring / Pinout
| Component | Arduino Pin |
| :--- | :---: |
| HC-SR04 `TRIG` | `D9` |
| HC-SR04 `ECHO` | `D10` |
| Servo Signal | `D6` |
| Power (`VCC` / `GND`) | `5V` / `GND` |

## Required Libraries
- `Servo` (built-in)

## How It Works
1. `getDistance()` measures echo time with a `30,000 µs` timeout and converts to centimeters.
2. When `0 < distance <= 20` cm, `doorServo.write(90)` opens the door, waits `3000 ms`, then returns to `0°`.
3. Serial Monitor (`9600` baud) logs distance and door state.

