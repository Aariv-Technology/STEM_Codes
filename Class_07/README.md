# Class 7 — Motors, Displays & Smart Sensing

Class 7 builds on Arduino fundamentals by introducing DC motor drivers (H-bridge), servo actuators, 7-segment and I2C LCD displays, gas/weather sensing, and optical pulse oximetry.

## Target Platform
- **Board:** Arduino Uno / Nano (5V logic)
- **Serial Monitor Baud Rate:** `9600` (Projects 1–7), `115200` (Project 8)

## Projects

| # | Project | Core Concepts | Libraries Required | Folder |
| :---: | :--- | :--- | :--- | :--- |
| 1 | DC Motor Direction Control | H-bridge logic (`L298N`), helper functions | None | [1_DC_MOTOR_DIRECTION_CONTROL](1_DC_MOTOR_DIRECTION_CONTROL/README.md) |
| 2 | Servo Potentiometer Control | Angle mapping, change detection | `Servo` | [2_SERVO_POTENTIOMETER_CONTROL](2_SERVO_POTENTIOMETER_CONTROL/README.md) |
| 3 | 7-Segment Counter | 2D lookup array, digital segment driving | None | [3_SEVEN_SEGMENT_COUNTER](3_SEVEN_SEGMENT_COUNTER/README.md) |
| 4 | Automatic Door Opener | Ultrasonic sensing + servo actuation | `Servo` | [4_AUTOMATIC_DOOR_OPENER](4_AUTOMATIC_DOOR_OPENER/README.md) |
| 5 | Fan Speed Controller | PWM speed steps, button debouncing | None | [5_FAN_SPEED_CONTROLLER](5_FAN_SPEED_CONTROLLER/README.md) |
| 6 | Gas Leak Alarm | MQ-2 analog thresholding, status LEDs | None | [6_GAS_LEAK_ALARM](6_GAS_LEAK_ALARM/README.md) |
| 7 | Weather Station | DHT11 + Rain sensor + 16x2 I2C LCD | `DHT sensor library`, `LiquidCrystal I2C` | [7_WEATHER_STATION](7_WEATHER_STATION/README.md) |
| 8 | Heart Rate & SpO2 Monitor | Non-blocking `millis()`, I2C bus sharing | `MAX30100lib`, `LiquidCrystal I2C` | [8_HEART_RATE_SPO2_MONITOR](8_HEART_RATE_SPO2_MONITOR/README.md) |

