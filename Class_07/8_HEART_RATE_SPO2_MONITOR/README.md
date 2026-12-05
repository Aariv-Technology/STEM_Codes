# Heart Rate & SpO2 Monitor (`8_HEART_RATE_SPO2_MONITOR.ino`)

## Overview
Measures heart rate (**BPM**) and blood oxygen saturation (**SpO2 %**) non-invasively using a **MAX30100** pulse oximeter sensor and displays live metrics on a **16×2 I2C LCD**.

## Components Required
- 1× Arduino Uno / Nano
- 1× MAX30100 Pulse Oximeter Sensor Module
- 1× 16×2 I2C LCD (`0x27`)
- Jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| MAX30100 `SDA` & I2C LCD `SDA` | `A4` | Shared I2C bus |
| MAX30100 `SCL` & I2C LCD `SCL` | `A5` | Shared I2C bus |
| MAX30100 `VIN` / `GND` | `5V` (or `3.3V` per module) / `GND` | Check module regulator |
| I2C LCD `VCC` / `GND` | `5V` / `GND` | — |

## Required Libraries
- `MAX30100lib` (by OXullo Intersecans)
- `LiquidCrystal I2C` (by Frank de Brabander)

## How It Works
1. `pox.update()` **must** execute continuously in `loop()` without any `delay()` calls; the sketch uses `millis()` to update the LCD and Serial Monitor (`115200` baud) every `1000 ms`.
2. Rest a fingertip lightly on the MAX30100 LED/photodiode window without pressing too hard (excessive pressure restricts capillary blood flow).

## Troubleshooting
- **`Sensor Failed!` on LCD:** Many low-cost purple/green `GY-MAX30100` boards pull the I2C lines to `1.8V` through onboard `4.7kΩ` resistors instead of `3.3V/5V`. If `pox.begin()` fails consistently, check your module's pull-up resistor configuration.
- **Serial garbled text:** Set Serial Monitor baud rate to **`115200`**.

