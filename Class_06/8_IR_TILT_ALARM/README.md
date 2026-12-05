# IR & Tilt Security Alarm (`8_IR_TILT_ALARM.ino`)

## Overview
A dual-sensor anti-theft / intrusion alarm combining an **IR obstacle sensor** and a **tilt sensor** with a buzzer. Triggering either sensor (`OR` logic) sounds the alarm and logs the exact alert source to Serial Monitor.

## Components Required
- 1× Arduino Uno / Nano
- 1× IR Obstacle Sensor Module (Active-LOW)
- 1× Tilt Sensor Module / Switch
- 1× Active Buzzer (5V)
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Active State |
| :--- | :---: | :--- |
| IR Sensor `OUT` | `D2` | `LOW` = Object detected |
| Tilt Sensor `OUT` | `D3` | `HIGH` = Tilted |
| Buzzer (`+`) | `D8` | `HIGH` = Alarm ON |
| Sensors `VCC` / `GND` | `5V` / `GND` | — |

## How It Works
1. Every `100 ms`, the sketch reads both `IR_PIN` and `TILT_PIN`.
2. If `irValue == LOW || tiltValue == HIGH`, the buzzer turns ON and Serial prints whether the IR sensor, tilt sensor, or both triggered.
3. When clear, the buzzer turns OFF and prints `Safe...`.

## Troubleshooting
- **IR always reads `LOW`:** Adjust the blue potentiometer on the IR module until the detection LED turns off with no obstacle present.

