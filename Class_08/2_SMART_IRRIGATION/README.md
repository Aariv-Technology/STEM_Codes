# Smart Irrigation with OLED & Bluetooth (`2_SMART_IRRIGATION.ino`)

## Overview
Combines automatic soil-moisture irrigation (with hysteresis `< 20%` ON / `> 80%` OFF), real-time status on a **128×64 SSD1306 I2C OLED**, and wireless **Bluetooth manual override** via an HC-05 module.

## Components Required
- 1× Arduino Uno / Nano
- 1× Soil Moisture Sensor
- 1× 1-Channel 5V Relay Module (Active-LOW) + Water Pump
- 1× 0.96" SSD1306 I2C OLED (`0x3C`)
- 1× HC-05 Bluetooth Module

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Soil Sensor `AO` | `A0` | `0–1023` mapped to `0–100%` |
| Relay `IN` | `D7` | `LOW` = Motor ON, `HIGH` = Motor OFF |
| HC-05 `TXD` / `RXD` | `D2` / `D3` | SoftwareSerial (`9600` baud) |
| OLED `SDA` / `SCL` | `A4` / `A5` | I2C address `0x3C` |

## Required Libraries
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `SoftwareSerial` (built-in)

## Bluetooth Commands
| Command | Mode / Action |
| :---: | :--- |
| `1` | Switch to **MANUAL** mode and turn Pump **ON** |
| `0` | Switch to **MANUAL** mode and turn Pump **OFF** |
| `A` | Return to **AUTO** soil-moisture control mode |

