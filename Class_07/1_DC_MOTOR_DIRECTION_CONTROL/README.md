# DC Motor Direction Control (`1_DC_MOTOR_DIRECTION_CONTROL.ino`)

## Overview
Controls two DC motors independently (clockwise, anti-clockwise, differential spin, and stop) using an **L298N Dual H-Bridge Motor Driver** and modular helper functions.

## Components Required
- 1× Arduino Uno / Nano
- 1× L298N Dual H-Bridge Motor Driver
- 2× DC Geared Motors
- 1× External 6V–12V Battery Pack (for L298N `12V/VCC`)
- Jumper wires

## Wiring / Pinout
| L298N Pin | Arduino / Power | Function |
| :--- | :---: | :--- |
| `IN1` | `D6` | Motor A direction 1 |
| `IN2` | `D7` | Motor A direction 2 |
| `IN3` | `D8` | Motor B direction 1 |
| `IN4` | `D9` | Motor B direction 2 |
| `ENA` / `ENB` | `5V` Jumper installed | Keeps both channels enabled at full speed |
| `12V` & `GND` | External Battery `+` / `-` | Motor power (tie `GND` to Arduino `GND`) |

## How It Works
The sketch cycles every `5 seconds` through four motion patterns:
1. Both motors clockwise
2. Both motors anti-clockwise
3. Motor A clockwise, Motor B anti-clockwise
4. Motor A anti-clockwise, Motor B clockwise
Followed by a `2 second` stop before repeating.

## Troubleshooting
- **Motors don't spin:** Confirm the `ENA` and `ENB` jumpers are seated on the L298N board and Arduino `GND` is connected to the battery `-` terminal.

