# Gas Leak Alarm (`6_GAS_LEAK_ALARM.ino`)

## Overview
Monitors combustible gas/smoke concentration using an **MQ-2** gas sensor, lighting a Green LED when air is clean and triggering a Red LED + buzzer alarm when readings reach `400` or higher.

## Components Required
- 1× Arduino Uno / Nano
- 1× MQ-2 Gas Sensor Module
- 1× Green LED + 1× Red LED + 2× 220Ω Resistors
- 1× Active Buzzer (5V)
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin |
| :--- | :---: |
| MQ-2 `AO` | `A0` |
| Green LED (`+`) | `D7` (via 220Ω resistor) |
| Red LED (`+`) | `D8` (via 220Ω resistor) |
| Buzzer (`+`) | `D9` |
| Power (`VCC` / `GND`) | `5V` / `GND` |

## How It Works & Calibration
1. Allow the MQ-2 heater element **1–2 minutes** to warm up on first power-on.
2. Open Serial Monitor (`9600` baud) to view clean-air baseline values (typically `100–250`).
3. Adjust `GAS_THRESHOLD` (`400` default) if your room baseline differs.

