# RFID Attendance System (`4_RFID_ATTENDANCE_SYSTEM.ino`)

## Overview
An **ESP32** classroom attendance logger combining an **MFRC522 RFID reader**, **SSD1306 OLED display**, **Wi-Fi NTP clock**, and **Serial registration**. Tracks up to `20` students and toggles **IN / OUT** status with timestamped logs.

## Components Required
- 1× ESP32 DevKit v1
- 1× MFRC522 RFID Reader + Cards/Tags (`3.3V`)
- 1× 0.96" SSD1306 I2C OLED (`0x3C`)
- 1× Tactile Pushbutton

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| MFRC522 `SDA (SS)` | `GPIO 5` | SPI Chip Select |
| MFRC522 `SCK` | `GPIO 18` | ESP32 VSPI SCK |
| MFRC522 `MOSI` | `GPIO 23` | ESP32 VSPI MOSI |
| MFRC522 `MISO` | `GPIO 19` | ESP32 VSPI MISO |
| MFRC522 `RST` | `GPIO 2` | Reset |
| MFRC522 `3.3V` / `GND` | `3.3V` / `GND` | — |
| OLED `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | I2C (`0x3C`) |
| Mode Pushbutton | `GPIO 4` & `GND` | `INPUT_PULLUP` |

## Required Libraries
- `MFRC522`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `WiFi`, `SPI`, `Wire`, `time.h` (ESP32 core built-in)

## Usage
1. Set `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD`, upload, and open Serial Monitor at **`115200`** baud (set line ending to *Newline*).
2. Press the mode button on `GPIO 4` to enter **`REGISTER MODE`**, scan a new RFID card, and type the student's name in Serial Monitor.
3. Press the button again for **`ATTENDANCE`** mode—each tap logs **`IN`** or **`OUT`** with the current NTP time on both OLED and Serial Monitor.

