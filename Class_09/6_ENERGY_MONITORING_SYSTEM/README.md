# IoT Energy Monitoring System (Class 9 — Project 6)

A two-stage **ESP32** AC electrical energy meter using a **ZMPT101B** AC voltage sensor, an **ACS712 (30A)** Hall-effect current sensor, and **Blynk IoT Cloud** telemetry (`V`, `A`, `W`, `kWh`).

> [!CAUTION]
> **AC Mains Safety Warning:** This project measures live **220V–240V AC** voltage and current. Never touch exposed terminals while plugged into mains power, mount high-voltage modules inside an insulated enclosure, and always calibrate/verify under instructor supervision.

> [!IMPORTANT]
> **ESP32 3.3V ADC Warning:** Standard `ACS712` boards operate at `5V` (quiescent output ~2.5V, peak up to ~4.5V). Use a resistive voltage divider on the `ACS712` output so `GPIO 34` never exceeds `3.3V`.

## Two-Step Workflow
1. [**Step 1 — Voltage Calibration (`VOLTAGE_CALIBRATION`)**](VOLTAGE_CALIBRATION/README.md): Run first while measuring a known AC reference voltage (e.g., `220V`) to find your module's exact `SENSITIVITY` constant.
2. [**Step 2 — Main Energy Monitor (`ENERGY_MONITORING_CODE`)**](ENERGY_MONITORING_CODE/README.md): Paste your calibrated `SENSITIVITY`, Wi-Fi credentials, and Blynk Auth Token, then upload to stream live `Voltage`, `Current`, `Power`, and `Energy` to Blynk.

## Unified Hardware Pinout (Both Sketches)
| Sensor | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| `ZMPT101B` Voltage Sensor `OUT` | `GPIO 35` | ADC1 input-only |
| `ACS712` Current Sensor `OUT` | `GPIO 34` | ADC1 input-only (via 5V→3.3V divider) |

