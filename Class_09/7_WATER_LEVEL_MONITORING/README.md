# IoT Water Level Monitoring (`7_WATER_LEVEL_MONITORING.ino`)

## Overview
Measures overhead tank water level percentage (`0–100%`) using an **HC-SR04** ultrasonic sensor with a **5-sample median filter** (eliminating splash/spike noise), streams data to **Blynk IoT**, and triggers smart push notifications (`tank_full` / `tank_empty`) without spam.

## Components Required
- 1× ESP32 DevKit v1
- 1× HC-SR04 Ultrasonic Sensor (or waterproof JSN-SR04T)
- `1kΩ` + `2kΩ` resistors (recommended voltage divider on `ECHO` if HC-SR04 is powered at 5V)

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| HC-SR04 `TRIG` | `GPIO 5` | — |
| HC-SR04 `ECHO` | `GPIO 18` | Step 5V `ECHO` down to 3.3V with voltage divider |
| HC-SR04 `VCC` / `GND` | `5V` / `GND` | — |

## Required Libraries
- `Blynk`
- `WiFi` (ESP32 core built-in)

## Blynk Setup
- **Datastreams:** `V0` = Water Level (`0–100%`), `V1` = Distance from sensor (`cm`).
- **Events:** Create two Blynk Events named `tank_full` (triggers at `>= 95%`) and `tank_empty` (triggers at `<= 10%`).
- Set `#define TANK_HEIGHT` (default `100.0` cm) to match your physical tank depth.

