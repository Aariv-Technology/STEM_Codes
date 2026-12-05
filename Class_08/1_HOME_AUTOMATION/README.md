# Bluetooth Home Automation (`1_HOME_AUTOMATION.ino`)

## Overview
Controls a room LED and a DC fan motor wirelessly from a smartphone Bluetooth Terminal app via an **HC-05 / HC-06** Bluetooth module connected to Arduino `SoftwareSerial` pins.

## Components Required
- 1× Arduino Uno / Nano
- 1× HC-05 (or HC-06) Bluetooth Module
- 1× LED + 1× 220Ω Resistor
- 1× L298N / L293D Motor Driver + 1× DC Fan Motor
- Optional: `1kΩ` + `2kΩ` voltage divider for HC-05 `RX` pin (3.3V logic protection)

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| HC-05 `TXD` | `D2` | Arduino SoftwareSerial `RX` |
| HC-05 `RXD` | `D3` | Arduino SoftwareSerial `TX` (use 1kΩ/2kΩ divider to 3.3V) |
| LED (`+`) | `D13` | Connect via 220Ω resistor |
| Motor Driver `IN1` / `IN2` | `D6` / `D7` | Controls Fan ON/OFF |

> [!WARNING]
> Always disconnect the HC-05 if using hardware `D0/D1`, or keep `D2/D3` as wired here so USB sketch uploads work seamlessly.

## Bluetooth Commands (`9600` baud, newline `\n` terminated)
| Command | Action |
| :--- | :--- |
| `LON` | Turn LED ON |
| `LOFF` | Turn LED OFF |
| `MON` | Turn Fan ON |
| `MOFF` | Turn Fan OFF |

