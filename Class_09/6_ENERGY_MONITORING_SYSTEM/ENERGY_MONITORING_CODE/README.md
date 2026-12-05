# Main Energy Monitoring Firmware (`ENERGY_MONITORING_CODE.ino`)

## Overview
Continuously measures AC RMS **Voltage (V)**, **Current (A)**, **Active Power (W)** (`V × I × PF`), and cumulative **Energy (kWh)**, printing telemetry to Serial (`115200` baud) and pushing live metrics to **Blynk IoT** every `1 second`.

## Wiring / Pinout
| Component | ESP32 Pin | Notes |
| :--- | :---: | :--- |
| ZMPT101B `OUT` | `GPIO 35` | Matches `VOLTAGE_CALIBRATION.ino` |
| ACS712 (30A) `OUT` | `GPIO 34` | `66 mV/A` sensitivity; ensure `<= 3.3V` input |

## Required Libraries
- `Blynk`
- `ZMPT101B`
- `ACS712`
- `WiFi` (ESP32 core built-in)

## Blynk Datastream Setup
| Virtual Pin | Parameter | Unit |
| :---: | :--- | :--- |
| `V0` | RMS Voltage | `V` |
| `V1` | RMS Current | `A` |
| `V2` | Active Power | `W` |
| `V3` | Cumulative Energy | `kWh` |

## Setup
1. Complete [`VOLTAGE_CALIBRATION`](../VOLTAGE_CALIBRATION/README.md) first and paste the calibrated value into `#define SENSITIVITY`.
2. Ensure **no AC load is running** during boot so `ACS.autoMidPoint()` calibrates the zero-current midpoint accurately.
3. Update `BLYNK_TEMPLATE_ID`, `BLYNK_AUTH_TOKEN`, `ssid`, and `pass`, then upload.

