# RFID Gate Entry System (`4_RFID_GATE_ENTRY.ino`)

## Overview
An access-control gate system using an **MFRC522 RFID reader**, **SSD1306 OLED display**, **mode pushbutton**, and **servo barrier**. Supports one-click card registration and automated gate entry for authorized cards.

## Components Required
- 1× Arduino Uno / Nano
- 1× MFRC522 RFID Reader + RFID Card / Keyfob (`3.3V` power!)
- 1× 0.96" SSD1306 I2C OLED (`0x3C`)
- 1× SG90 Servo Motor
- 1× Tactile Pushbutton

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| MFRC522 `SDA (SS)` | `D10` | SPI Chip Select |
| MFRC522 `SCK` | `D13` | SPI Clock |
| MFRC522 `MOSI` | `D11` | SPI MOSI |
| MFRC522 `MISO` | `D12` | SPI MISO |
| MFRC522 `RST` | `D9` | Reset |
| MFRC522 `3.3V` / `GND` | `3.3V` / `GND` | **Do NOT connect MFRC522 VCC to 5V** |
| OLED `SDA` / `SCL` | `A4` / `A5` | I2C (`0x3C`) |
| Mode Pushbutton | `D2` & `GND` | `INPUT_PULLUP` |
| Gate Servo | `D6` | `0°` = Closed, `90°` = Open |

## Required Libraries
- `MFRC522`
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `Servo` (built-in)
- `SPI` & `Wire` (built-in)

## Usage
1. Press the button on `D2` to toggle to **`MODE: REGISTER`** and tap your RFID card to save its UID.
2. Press the button again to return to **`MODE: SCAN`**.
3. Tap the registered card → OLED shows **`ACCESS GRANTED`** and the gate opens for `3 seconds`; any other card shows **`ACCESS DENIED`**.

