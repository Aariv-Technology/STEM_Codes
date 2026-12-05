# Smart Parking Booking System (`5_SMART_PARKING_SYSTEM.ino`)

## Overview
Creates a standalone **ESP32 Wi-Fi Hotspot (`SmartParking`)** hosting a live auto-refreshing parking web dashboard. A driver must first be detected at the entrance gate IR sensor (`GATE_IR`) before booking either **Slot 1** or **Slot 2**; confirming a booking opens the servo barrier for `5 seconds`.

## Components Required
- 1× ESP32 DevKit v1
- 3× IR Obstacle Sensors (`GATE_IR`, `SLOT1_IR`, `SLOT2_IR`)
- 1× SG90 Servo Motor
- External 5V power recommended for servo

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| Gate IR Sensor `OUT` | `GPIO 5` | `LOW` = Car waiting at gate |
| Slot 1 IR Sensor `OUT` | `GPIO 18` | `LOW` = Slot 1 occupied |
| Slot 2 IR Sensor `OUT` | `GPIO 19` | `LOW` = Slot 2 occupied |
| Gate Servo Signal | `GPIO 4` | `0°` = Closed, `90°` = Open |

## Required Libraries
- `ESP32Servo`
- `WiFi`, `WebServer` (ESP32 core built-in)

## Usage
1. Set `apPassword` (minimum 8 characters) in `5_SMART_PARKING_SYSTEM.ino` and upload to ESP32.
2. Connect your phone/laptop to the **`SmartParking`** Wi-Fi hotspot.
3. Check Serial Monitor (`115200` baud) for the AP IP address (typically `192.168.4.1`) and open `http://192.168.4.1/` in a browser.
4. Place a toy car in front of `GATE_IR`—booking buttons appear automatically for available slots!

