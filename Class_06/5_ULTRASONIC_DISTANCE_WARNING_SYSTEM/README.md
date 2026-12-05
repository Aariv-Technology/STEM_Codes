# Ultrasonic Distance Warning System (`5_ULTRASONIC_DISTANCE_WARNING_SYSTEM.ino`)

## Overview
A proximity parking/obstacle warning system using an **HC-SR04** ultrasonic sensor and an active buzzer. As an object moves closer within `30 cm`, the buzzer beeps progressively faster.

## Components Required
- 1× Arduino Uno / Nano
- 1× HC-SR04 Ultrasonic Sensor
- 1× Active Buzzer (5V)
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin |
| :--- | :---: |
| HC-SR04 `VCC` | `5V` |
| HC-SR04 `GND` | `GND` |
| HC-SR04 `TRIG` | `D9` |
| HC-SR04 `ECHO` | `D10` |
| Buzzer (`+`) | `D8` |
| Buzzer (`-`) | `GND` |

## How It Works
1. `getDistance()` sends a 10 µs ultrasonic trigger pulse on `D9` and measures the echo duration on `D10` using `pulseIn(ECHO, HIGH, 30000)`.
2. Distance is calculated as `duration * 0.0343 / 2` cm (half the round-trip travel time at the speed of sound).
3. For `1–30 cm`, `map(distance, 1, 30, 10, 1000)` scales the pause between 50 ms beeps from `10 ms` (very close) to `1000 ms` (farther away).
4. Beyond `30 cm` (or timeout `0`), the buzzer stays OFF.

## Expected Serial Output (`9600` baud)
```text
Distance: 42 cm
Distance: 18 cm
Distance: 6 cm
```

