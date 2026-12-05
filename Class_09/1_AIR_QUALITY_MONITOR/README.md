# IoT Air Quality Monitor (`1_AIR_QUALITY_MONITOR.ino`)

## Overview
Measures ambient **temperature**, **humidity** (DHT11), and **air quality** (MQ-135) using an **ESP32**, classifies air status (`GOOD`, `MODERATE`, `POOR`), lights an onboard alert LED on poor air quality, and streams telemetry every `2 seconds` to the **Blynk IoT Cloud**.

## Components Required
- 1× ESP32 DevKit v1
- 1× DHT11 Temperature & Humidity Sensor
- 1× MQ-135 Air Quality Gas Sensor
- Jumper wires

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| MQ-135 `AO` | `GPIO 34` | ADC1 input-only pin (`0–4095`); use voltage divider if module outputs >3.3V |
| DHT11 `DATA` | `GPIO 4` | — |
| Alert LED (Built-in) | `GPIO 2` | Turns ON when air quality is `POOR` (`>= 2500`) |

## Required Libraries
- `Blynk` (by Volodymyr Shymanskyy)
- `DHT sensor library` + `Adafruit Unified Sensor`
- `WiFi` (ESP32 core built-in)

## Blynk Datastream Setup
| Virtual Pin | Data Type | Range / Unit | Description |
| :---: | :--- | :--- | :--- |
| `V0` | Double | °C | Temperature |
| `V1` | Double | % | Humidity |
| `V2` | Integer | `0–4095` | MQ-135 raw ADC reading |
| `V3` | String | `GOOD` / `MODERATE` / `POOR` | Air quality classification |

## Setup
1. Update `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, `BLYNK_AUTH_TOKEN`, `ssid`, and `pass` at the top of `1_AIR_QUALITY_MONITOR.ino`.
2. Select **ESP32 Dev Module**, upload, and open Serial Monitor at **`115200`** baud.

