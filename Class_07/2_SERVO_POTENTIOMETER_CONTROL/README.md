# Servo Control with Potentiometer (`2_SERVO_POTENTIOMETER_CONTROL.ino`)

## Overview
Controls the angular position (`0°–180°`) of an SG90/MG90S servo motor smoothly in real time using a rotary potentiometer, updating the servo only when the angle changes to minimize jitter.

## Components Required
- 1× Arduino Uno / Nano
- 1× SG90 / MG90S Servo Motor
- 1× 10kΩ Potentiometer
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Potentiometer Outer Pins | `5V` and `GND` | — |
| Potentiometer Wiper (Middle) | `A0` | Reads `0–1023` |
| Servo Signal (Orange/Yellow) | `D9` | PWM control |
| Servo `VCC` (Red) / `GND` (Brown) | `5V` / `GND` | Use external 5V supply for heavy-load servos |

## Required Libraries
- `Servo` (built-in with Arduino IDE)

## How It Works
1. Reads `potValue` (`0–1023`), maps and clamps it to `0–180°`.
2. Compares against `lastAngle`; only calls `myServo.write(angle)` and prints to Serial (`9600` baud) when the angle changes.

