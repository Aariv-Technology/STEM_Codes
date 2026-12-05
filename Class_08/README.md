# Class 8 — Embedded Automation & Smart Systems

Class 8 integrates wireless Bluetooth communication, OLED graphics, RFID authentication, solar tracking, safety interlocks, and audio synthesis into complete multi-component Arduino systems.

## Target Platform
- **Board:** Arduino Uno / Nano (5V logic)
- **Serial Monitor Baud Rate:** `9600`

## Projects

| # | Project | Core Concepts | Libraries Required | Folder |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Bluetooth Home Automation | UART `SoftwareSerial`, string commands | `SoftwareSerial` (built-in) | [1_HOME_AUTOMATION](1_HOME_AUTOMATION/README.md) |
| 2 | Smart Irrigation (OLED + BT) | Auto/manual mode override, OLED UI | `Adafruit GFX Library`, `Adafruit SSD1306`, `SoftwareSerial` | [2_SMART_IRRIGATION](2_SMART_IRRIGATION/README.md) |
| 3 | Solar Panel Alignment System | Dual-LDR differential light tracking | `Servo` | [3_SOLAR_PANEL_ALIGNMENT_SYSTEM](3_SOLAR_PANEL_ALIGNMENT_SYSTEM/README.md) |
| 4 | RFID Gate Entry System | SPI MFRC522 UID registration & access | `MFRC522`, `Adafruit GFX Library`, `Adafruit SSD1306`, `Servo` | [4_RFID_GATE_ENTRY](4_RFID_GATE_ENTRY/README.md) |
| 5 | Automatic Railway Gate | Dual IR state-machine interlocking | `Servo` | [5_RAILWAY_GATE](5_RAILWAY_GATE/README.md) |
| 6 | Home Gas Safety System | Emergency vent + power cutoff interlock | `Servo` | [6_HOME_GAS_SAFETY_SYSTEM](6_HOME_GAS_SAFETY_SYSTEM/README.md) |
| 7 | Arduino 4-Key Piano | Multi-button chord matrix, `tone()` | None | [7_ARDUINO_PIANO](7_ARDUINO_PIANO/README.md) |
| 8 | Reaction Timer Game | Random delay, `millis()` timing, OLED | `Adafruit GFX Library`, `Adafruit SSD1306` | [8_REACTION_TIMER_GAME](8_REACTION_TIMER_GAME/README.md) |

