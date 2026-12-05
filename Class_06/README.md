# Class 6 — Foundations of Electronics & Arduino

Class 6 introduces students to core electronics and physical computing: non-programmable **555 Timer IC** circuits followed by foundational **Arduino Uno** digital I/O, analog sensors, PWM brightness control, and basic relay/buzzer automation.

## Target Platform
- **Hardware Projects (1–2):** NE555 Timer IC on breadboard (no microcontroller code required)
- **Microcontroller Projects (3–8):** Arduino Uno / Nano (5V logic)
- **Serial Monitor Baud Rate:** `9600`

## Projects

| # | Project | Core Concepts | Key Components | Folder |
| :---: | :--- | :--- | :--- | :--- |
| 1 | 555 Timer LED Blink | Astable multivibrator, RC timing | NE555 IC, LED, Resistors, Capacitor | [1_555_LED_BLINK](1_555_LED_BLINK/README.md) |
| 2 | 555 Timer Delay On/Off | Monostable delay timer | NE555 IC, Potentiometer, Relay/LED | [2_555_DELAY_ON_OFF](2_555_DELAY_ON_OFF/README.md) |
| 3.1 | LED Blink | `pinMode`, `digitalWrite`, `delay` | LED, 220Ω Resistor | [1_LED_BLINK](3_DIGITAL_OUTPUT_INPUT/1_LED_BLINK/README.md) |
| 3.2 | LED Pushbutton Control | `INPUT_PULLUP`, `digitalRead`, `if/else` | Pushbutton, LED | [2_LED_PUSHBUTTON](3_DIGITAL_OUTPUT_INPUT/2_LED_PUSHBUTTON/README.md) |
| 4 | Automatic Night Lamp | `analogRead`, voltage divider, threshold | LDR, 10kΩ Resistor, LED | [4_AUTOMATIC_NIGHT_LAMP](4_AUTOMATIC_NIGHT_LAMP/README.md) |
| 5 | Ultrasonic Distance Warning | `pulseIn`, time-of-flight, `map()` | HC-SR04, Active Buzzer | [5_ULTRASONIC_DISTANCE_WARNING_SYSTEM](5_ULTRASONIC_DISTANCE_WARNING_SYSTEM/README.md) |
| 6 | Smart Irrigation | Soil moisture sensing, hysteresis | Soil Sensor, 1-Ch Relay, Water Pump | [6_SMART_IRRIGATION](6_SMART_IRRIGATION/README.md) |
| 7 | PWM LED Potentiometer | `analogRead` (0–1023) → `analogWrite` (0–255) | Potentiometer, LED, 220Ω Resistor | [7_PWM_LED_POTENTIOMETER](7_PWM_LED_POTENTIOMETER/README.md) |
| 8 | IR & Tilt Alarm | Multi-sensor `OR` logic, digital alerts | IR Sensor, Tilt Switch, Buzzer | [8_IR_TILT_ALARM](8_IR_TILT_ALARM/README.md) |

## Libraries Required
No external Arduino libraries are required for Class 6—every sketch uses built-in Arduino core functions.

