# Touch & Cloud Home Automation (`2_TOUCH_CLOUD_CONTROL.ino`)

## Overview
Dual-control smart switch powered by an **ESP32**: toggle a relay-connected appliance either locally via a **TTP223 capacitive touch sensor** or remotely from anywhere using a **Blynk Cloud** push button (`V0`).

## Components Required
- 1× ESP32 DevKit v1
- 1× TTP223 Capacitive Touch Sensor (`3.3V`)
- 1× 1-Channel Relay Module (Active-LOW)
- Jumper wires

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| TTP223 Touch `SIG` | `GPIO 5` | Reads `HIGH` on touch |
| Relay `IN` | `GPIO 23` | Active-LOW (`LOW` = ON, `HIGH` = OFF) |
| Wi-Fi Status LED (Built-in) | `GPIO 2` | Blinks while connecting, solid ON when connected |
| Touch `VCC` / `GND` | `3.3V` / `GND` | — |

## Required Libraries
- `Blynk` (by Volodymyr Shymanskyy)
- `WiFi` (ESP32 core built-in)

## Blynk Setup
1. Create a **Push Button** widget (not Switch) bound to **`V0`** (`0` / `1`).
2. Update `BLYNK_TEMPLATE_ID`, `BLYNK_AUTH_TOKEN`, `ssid`, and `pass` in `2_TOUCH_CLOUD_CONTROL.ino`.
3. Upload to ESP32 and monitor at **`115200`** baud.

