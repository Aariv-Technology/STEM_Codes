# Class 9 — IoT Cloud, Web Servers & Computer Vision AI

Class 9 transitions students to **32-bit Wi-Fi microcontrollers (ESP32)**—covering Blynk IoT dashboards, local HTTP web servers, NTP real-time clocks, and AC power telemetry—plus **Python Computer Vision & Deep Learning** for live facial emotion recognition.

## Target Platforms
- **Projects 1–7:** ESP32 DevKit v1 (3.3V logic, `115200` Serial baud rate)
- **Project 8:** Python 3 with OpenCV & DeepFace

## Projects

| # | Project | Platform / Tech | Key Libraries | Folder |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Air Quality Monitor | ESP32 + Blynk IoT | `Blynk`, `DHT sensor library` | [1_AIR_QUALITY_MONITOR](1_AIR_QUALITY_MONITOR/README.md) |
| 2 | Touch & Cloud Control | ESP32 + Blynk IoT | `Blynk` | [2_TOUCH_CLOUD_CONTROL](2_TOUCH_CLOUD_CONTROL/README.md) |
| 3 | Smart School Bell | ESP32 + NTP + WebServer + OLED | `Adafruit GFX Library`, `Adafruit SSD1306` | [3_SMART_SCHOOL_BELL](3_SMART_SCHOOL_BELL/README.md) |
| 4 | RFID Attendance System | ESP32 + NTP + MFRC522 + OLED | `MFRC522`, `Adafruit GFX Library`, `Adafruit SSD1306` | [4_RFID_ATTENDANCE_SYSTEM](4_RFID_ATTENDANCE_SYSTEM/README.md) |
| 5 | Smart Parking System | ESP32 SoftAP WebServer + Servo | `ESP32Servo` | [5_SMART_PARKING_SYSTEM](5_SMART_PARKING_SYSTEM/README.md) |
| 6 | Energy Monitoring System | ESP32 + ZMPT101B + ACS712 + Blynk | `Blynk`, `ZMPT101B`, `ACS712` | [6_ENERGY_MONITORING_SYSTEM](6_ENERGY_MONITORING_SYSTEM/README.md) |
| 7 | Water Level Monitoring | ESP32 + HC-SR04 + Blynk Events | `Blynk` | [7_WATER_LEVEL_MONITORING](7_WATER_LEVEL_MONITORING/README.md) |
| 8 | Face Emotion Detection | Python 3 + Webcam AI | `opencv-python`, `deepface`, `tf-keras` | [8_EMOTION_DETECTION](8_EMOTION_DETECTION/README.md) |

> [!NOTE]
> Remember to replace `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, `YOUR_BLYNK_TEMPLATE_ID`, and `YOUR_BLYNK_AUTH_TOKEN` in Projects 1–4, 6, and 7 before flashing your ESP32.

