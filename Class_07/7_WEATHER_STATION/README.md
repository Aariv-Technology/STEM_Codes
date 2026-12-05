# Weather Station (`7_WEATHER_STATION.ino`)

## Overview
Reads ambient temperature and humidity from a **DHT11** sensor and precipitation levels from an analog **Rain Sensor**, displaying live readings and rain classification on a **16×2 I2C LCD** and Serial Monitor.

## Components Required
- 1× Arduino Uno / Nano
- 1× DHT11 Temperature & Humidity Sensor Module
- 1× Rain Drop Sensor Module
- 1× 16×2 LCD with I2C Backpack (`0x27`)
- Jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| DHT11 `DATA` | `D7` | — |
| Rain Sensor `AO` | `A0` | `0` = Heavy rain, `1023` = Dry |
| I2C LCD `SDA` | `A4` | Hardware I2C |
| I2C LCD `SCL` | `A5` | Hardware I2C |
| Power (`VCC` / `GND`) | `5V` / `GND` | — |

## Required Libraries
- `DHT sensor library` (by Adafruit) + `Adafruit Unified Sensor`
- `LiquidCrystal I2C` (by Frank de Brabander)

## Rain Classification Thresholds
- `< 300`: `Heavy Rain`
- `300–599`: `Light Rain`
- `600–799`: `Drizzle`
- `>= 800`: `No Rain`

## Troubleshooting
- **Blank LCD blocks or no text:** Adjust the blue contrast potentiometer on the I2C backpack, or run an I2C scanner if your LCD address is `0x3F` instead of `0x27`.
- **`Sensor Error!` shown:** Verify DHT11 3-pin vs 4-pin wiring (`DATA` on `D7`).

