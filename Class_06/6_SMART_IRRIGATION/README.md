# Smart Irrigation System (`6_SMART_IRRIGATION.ino`)

## Overview
Monitors soil moisture with an analog soil moisture sensor and automatically switches a water pump via a relay module using **hysteresis** thresholds (`<= 20%` ON, `>= 80%` OFF) to prevent rapid relay chatter.

## Components Required
- 1× Arduino Uno / Nano
- 1× Capacitive or Resistive Soil Moisture Sensor
- 1× 1-Channel 5V Relay Module (Active-LOW)
- 1× Mini Water Pump + External DC Power Supply
- Jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Soil Sensor `AO` | `A0` | Analog output (`1023` dry, `0` wet) |
| Soil Sensor `VCC` / `GND` | `5V` / `GND` | — |
| Relay `IN` | `D7` | `LOW` = Pump ON, `HIGH` = Pump OFF |
| Relay `VCC` / `GND` | `5V` / `GND` | — |

## How It Works
1. `analogRead(SOIL_PIN)` reads `0–1023`, mapped and clamped to `0–100%` (`1023 → 0%`, `0 → 100%`).
2. When `moisture <= 20%`, Pin 7 goes `LOW` to energize the relay and turn the pump ON.
3. When `moisture >= 80%`, Pin 7 goes `HIGH` to turn the pump OFF.
4. Between `21%` and `79%`, the pump maintains its current state.

## Expected Serial Output (`9600` baud)
```text
Smart Irrigation Ready!
Moisture: 15%
Soil DRY — Pump ON
Moisture: 82%
Soil WET — Pump OFF
```

