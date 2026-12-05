# Automatic Railway Gate System (`5_RAILWAY_GATE.ino`)

## Overview
Simulates an automated railway level crossing using two **IR obstacle sensors** placed along the track, **Red/Green traffic signal LEDs**, and a **servo crossing barrier** with state tracking.

## Components Required
- 1× Arduino Uno / Nano
- 2× IR Obstacle Sensors (`IR1` arrival, `IR2` departure)
- 1× SG90 Servo Motor
- 1× Red LED + 1× Green LED + 2× 220Ω Resistors

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| `IR1` (Arrival Sensor) | `D2` | `LOW` = Train approaching |
| `IR2` (Departure Sensor) | `D3` | `LOW` = Train cleared crossing |
| Red LED (`+`) | `D4` | ON when gate closed |
| Green LED (`+`) | `D5` | ON when gate open |
| Gate Servo | `D9` | `90°` = Open, `0°` = Closed |

## Required Libraries
- `Servo` (built-in)

## How It Works
1. Starts with the barrier **OPEN** (`90°`) and Green LED ON.
2. When `IR1` reads `LOW` and `!gateClosed`, the servo lowers to `0°`, Red LED turns ON, and `gateClosed` becomes `true`.
3. When `IR2` reads `LOW` and `gateClosed`, the servo raises to `90°`, Green LED turns ON, and `gateClosed` resets to `false`.

