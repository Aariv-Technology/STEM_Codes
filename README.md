# Aariv Technology — STEM Book Codes (Grades 6–9)

Official code repository and hardware documentation for the **Aariv Technology STEM Curriculum (Classes 6 to 9)**. Every project includes verified, ready-to-upload code, wiring pinouts, required libraries, setup instructions, and troubleshooting guides.

---

## Curriculum Overview

| Class | Focus Area | Primary Hardware / Platform | Projects | Guide |
| :--- | :--- | :--- | :---: | :--- |
| **Class 6** | 555 Timer Circuits, Digital I/O, Analog Sensors & Basic Automation | 555 Timer IC, Arduino Uno (5V) | 8 (9 modules) | [Class_06/README.md](Class_06/README.md) |
| **Class 7** | Actuators, Motor Drivers, Displays & Environmental/Health Sensors | Arduino Uno / Nano (5V) | 8 | [Class_07/README.md](Class_07/README.md) |
| **Class 8** | Bluetooth Automation, RFID Access, Safety & Multi-Sensor Systems | Arduino Uno / Nano + OLED / HC-05 / RFID | 8 | [Class_08/README.md](Class_08/README.md) |
| **Class 9** | ESP32 IoT Cloud (Blynk), Local Web Servers, AC Energy Monitoring & AI | ESP32 DevKit v1 (3.3V) & Python 3 | 8 (9 modules) | [Class_09/README.md](Class_09/README.md) |

---

## Complete Project Index

### [Class 6 — Foundations of Electronics & Arduino](Class_06/README.md)
1. [555 Timer LED Blink](Class_06/1_555_LED_BLINK/README.md) *(Hardware-only circuit)*
2. [555 Timer Auto On/Off Delay](Class_06/2_555_DELAY_ON_OFF/README.md) *(Hardware-only circuit)*
3. [Digital Output & Input](Class_06/3_DIGITAL_OUTPUT_INPUT/README.md)
   - [3.1 LED Blink](Class_06/3_DIGITAL_OUTPUT_INPUT/1_LED_BLINK/README.md)
   - [3.2 LED Pushbutton Control](Class_06/3_DIGITAL_OUTPUT_INPUT/2_LED_PUSHBUTTON/README.md)
4. [Automatic Night Lamp (LDR)](Class_06/4_AUTOMATIC_NIGHT_LAMP/README.md)
5. [Ultrasonic Distance Warning System](Class_06/5_ULTRASONIC_DISTANCE_WARNING_SYSTEM/README.md)
6. [Smart Irrigation System](Class_06/6_SMART_IRRIGATION/README.md)
7. [PWM LED Brightness Control (Potentiometer)](Class_06/7_PWM_LED_POTENTIOMETER/README.md)
8. [IR & Tilt Security Alarm](Class_06/8_IR_TILT_ALARM/README.md)

### [Class 7 — Motors, Displays & Smart Sensing](Class_07/README.md)
1. [DC Motor Direction Control (L298N)](Class_07/1_DC_MOTOR_DIRECTION_CONTROL/README.md)
2. [Servo Control with Potentiometer](Class_07/2_SERVO_POTENTIOMETER_CONTROL/README.md)
3. [7-Segment Digit Counter (0–9)](Class_07/3_SEVEN_SEGMENT_COUNTER/README.md)
4. [Automatic Door Opener (Ultrasonic + Servo)](Class_07/4_AUTOMATIC_DOOR_OPENER/README.md)
5. [Fan Speed Controller (PWM + Pushbutton)](Class_07/5_FAN_SPEED_CONTROLLER/README.md)
6. [Gas Leak Alarm (MQ-2)](Class_07/6_GAS_LEAK_ALARM/README.md)
7. [Weather Station (DHT11 + Rain Sensor + I2C LCD)](Class_07/7_WEATHER_STATION/README.md)
8. [Heart Rate & SpO2 Monitor (MAX30100 + I2C LCD)](Class_07/8_HEART_RATE_SPO2_MONITOR/README.md)

### [Class 8 — Embedded Automation & Smart Systems](Class_08/README.md)
1. [Bluetooth Home Automation (HC-05)](Class_08/1_HOME_AUTOMATION/README.md)
2. [Smart Irrigation with OLED & Bluetooth](Class_08/2_SMART_IRRIGATION/README.md)
3. [Arduino Solar Panel Alignment System](Class_08/3_SOLAR_PANEL_ALIGNMENT_SYSTEM/README.md)
4. [RFID Gate Entry System](Class_08/4_RFID_GATE_ENTRY/README.md)
5. [Automatic Railway Gate System](Class_08/5_RAILWAY_GATE/README.md)
6. [Home Gas Safety System](Class_08/6_HOME_GAS_SAFETY_SYSTEM/README.md)
7. [Arduino 4-Key Piano](Class_08/7_ARDUINO_PIANO/README.md)
8. [Reaction Timer Game (OLED)](Class_08/8_REACTION_TIMER_GAME/README.md)

### [Class 9 — IoT Cloud, Web Servers & Computer Vision AI](Class_09/README.md)
1. [IoT Air Quality Monitor (ESP32 + Blynk)](Class_09/1_AIR_QUALITY_MONITOR/README.md)
2. [Touch & Cloud Home Automation (ESP32 + Blynk)](Class_09/2_TOUCH_CLOUD_CONTROL/README.md)
3. [Smart School Bell System (ESP32 + NTP + Web UI)](Class_09/3_SMART_SCHOOL_BELL/README.md)
4. [RFID Attendance System (ESP32 + NTP + OLED)](Class_09/4_RFID_ATTENDANCE_SYSTEM/README.md)
5. [Smart Parking Booking System (ESP32 AP Web Server)](Class_09/5_SMART_PARKING_SYSTEM/README.md)
6. [IoT Energy Monitoring System (ZMPT101B + ACS712 + Blynk)](Class_09/6_ENERGY_MONITORING_SYSTEM/README.md)
   - [6A Voltage Sensor Calibration](Class_09/6_ENERGY_MONITORING_SYSTEM/VOLTAGE_CALIBRATION/README.md)
   - [6B Main Energy Monitoring Firmware](Class_09/6_ENERGY_MONITORING_SYSTEM/ENERGY_MONITORING_CODE/README.md)
7. [IoT Water Level Monitoring (ESP32 + HC-SR04 + Blynk)](Class_09/7_WATER_LEVEL_MONITORING/README.md)
8. [Real-Time Face Emotion Detection (Python + OpenCV + DeepFace)](Class_09/8_EMOTION_DETECTION/README.md)

---

## Prerequisites & Environment Setup

### 1. Arduino IDE (Classes 6–9 Embedded Projects)
1. Install **Arduino IDE 2.x** (or `arduino-cli`).
2. For **Classes 6–8**, select board **Arduino Uno** (or Arduino Nano with appropriate processor).
3. For **Class 9 (Projects 1–7)**, add the ESP32 Board Manager URL in *Preferences → Additional Boards Manager URLs*:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
   Then install **`esp32` by Espressif Systems** via *Boards Manager* and select **ESP32 Dev Module**.

### 2. Required Arduino Libraries
Install via **Arduino IDE → Library Manager** (or `arduino-cli lib install`):
- `Servo` *(built-in / Arduino)* — Class 7 & Class 8
- `DHT sensor library` + `Adafruit Unified Sensor` — Class 7 (`7_WEATHER_STATION`), Class 9 (`1_AIR_QUALITY_MONITOR`)
- `LiquidCrystal I2C` *(by Frank de Brabander)* — Class 7 (`7_WEATHER_STATION`, `8_HEART_RATE_SPO2_MONITOR`)
- `MAX30100lib` *(by OXullo Intersecans)* — Class 7 (`8_HEART_RATE_SPO2_MONITOR`)
- `Adafruit GFX Library` + `Adafruit SSD1306` — Class 8 & Class 9 OLED projects
- `MFRC522` *(by GithubCommunity)* — Class 8 (`4_RFID_GATE_ENTRY`), Class 9 (`4_RFID_ATTENDANCE_SYSTEM`)
- `Blynk` *(by Volodymyr Shymanskyy)* — Class 9 (`1_AIR_QUALITY_MONITOR`, `2_TOUCH_CLOUD_CONTROL`, `6_ENERGY_MONITORING_SYSTEM`, `7_WATER_LEVEL_MONITORING`)
- `ESP32Servo` — Class 9 (`5_SMART_PARKING_SYSTEM`)
- `ZMPT101B` + `ACS712` — Class 9 (`6_ENERGY_MONITORING_SYSTEM`)

### 3. Python 3 Setup (Class 9 Project 8 — Emotion Detection)
```bash
cd Class_09/8_EMOTION_DETECTION
python3 -m venv .venv
source .venv/bin/activate   # Windows: .venv\Scripts\activate
pip install -r requirements.txt
python emotion_detection.py
```

---

## Configuration & Safety Guidelines

> [!IMPORTANT]
> **Credentials & API Tokens:** All Wi-Fi SSIDs, passwords, and Blynk Auth Tokens in Class 9 use placeholders (`YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, `YOUR_BLYNK_AUTH_TOKEN`, `YOUR_BLYNK_TEMPLATE_ID`). Update these locally before uploading to your ESP32, and **never commit real credentials** to version control.

> [!CAUTION]
> **High-Voltage & Electrical Safety:**
> - **Class 9 Project 6 (`6_ENERGY_MONITORING_SYSTEM`)** connects to **220V–240V AC mains** through `ZMPT101B` and `ACS712` modules. Build and test only under qualified instructor supervision with insulated enclosures and power disconnected during wiring.
> - **ESP32 3.3V Logic:** ESP32 GPIO/ADC pins are **3.3V max** (not 5V tolerant). Use voltage dividers for 5V sensors (`HC-SR04` ECHO, `ACS712` analog output) when wiring to an ESP32.
> - **Relays & Motors:** Use external 5V–12V power supplies for DC motors, pumps, and servos rather than drawing motor current directly from the Arduino/ESP32 5V/3.3V regulator pins.

