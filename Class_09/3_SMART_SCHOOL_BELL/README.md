# Smart School Bell System (`3_SMART_SCHOOL_BELL.ino`)

## Overview
An **ESP32** automated school bell synchronized to real-world **NTP internet time** (`pool.ntp.org`, IST `+5:30`), featuring an **SSD1306 OLED clock**, Wi-Fi status LED, and a built-in **HTTP web interface** to schedule 3 bell timings or ring the bell manually.

## Components Required
- 1× ESP32 DevKit v1
- 1× 0.96" SSD1306 I2C OLED (`0x3C`)
- 1× Active Buzzer (3.3V/5V compatible via transistor if needed)
- Jumper wires

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| OLED `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Hardware I2C (`0x3C`) |
| Buzzer (`+`) | `GPIO 18` | Rings for `5 seconds` per trigger |
| Wi-Fi Status LED | `GPIO 2` | Built-in ESP32 LED |

## Required Libraries
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `WiFi`, `WebServer`, `Wire`, `time.h` (ESP32 core built-in)

## Setup & Usage
1. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` (and adjust `gmtOffset_sec = 19800` if outside IST `+5:30`).
2. Upload and open Serial Monitor (`115200` baud) or view the OLED screen to note the ESP32's IP address.
3. Open `http://<ESP32_IP>/` in a browser on the same Wi-Fi network to edit **Bell 1–3** (`HH:MM`, 24-hour format) or click **RING BELL**.

