# Voltage Sensor Calibration (`VOLTAGE_CALIBRATION.ino`)

## Overview
Determines the exact sensitivity multiplier for your **ZMPT101B** AC voltage sensor module against a known mains voltage (`ACTUAL_VOLTAGE = 220.0f`) before running the main energy monitor.

## Wiring / Pinout
| Component | ESP32 Pin |
| :--- | :---: |
| ZMPT101B `OUT` | `GPIO 35` |
| ZMPT101B `VCC` / `GND` | `3.3V` (or `5V` if output kept `<= 3.3V`) / `GND` |

## Required Libraries
- `ZMPT101B`

## How to Calibrate
1. Measure your actual AC mains RMS voltage with a multimeter and update `ACTUAL_VOLTAGE` (default `220.0f`).
2. Upload `VOLTAGE_CALIBRATION.ino` and open Serial Monitor at **`115200`** baud.
3. The sketch sweeps `sensitivityValue` from `0.0` to `1000.0` in `0.25` steps until `getRmsVoltage()` matches `ACTUAL_VOLTAGE ± 1.0V`.
4. Copy the printed **`Sensitivity Value`** into `#define SENSITIVITY` inside [`ENERGY_MONITORING_CODE.ino`](../ENERGY_MONITORING_CODE/ENERGY_MONITORING_CODE.ino).

