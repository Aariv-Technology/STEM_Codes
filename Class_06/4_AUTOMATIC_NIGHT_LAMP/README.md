# Automatic Night Lamp (`4_AUTOMATIC_NIGHT_LAMP.ino`)

## Overview
Automatically turns an LED ON when ambient light drops (darkness) and OFF when light returns, using a Light Dependent Resistor (LDR) voltage divider read via Arduino's 10-bit ADC.

## Components Required
- 1× Arduino Uno / Nano
- 1× LDR (Photoresistor)
- 1× 10kΩ Resistor (for voltage divider)
- 1× LED + 1× 220Ω Resistor
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| LDR + 10kΩ Divider Junction | `A0` | `5V — [10kΩ] — A0 — [LDR] — GND` |
| LED Anode (`+`) | `D13` | Connect via 220Ω resistor |
| LED Cathode (`-`) | `GND` | — |

> [!NOTE]
> The threshold `ldrValue > 512` assumes `5V → 10kΩ → A0 → LDR → GND`, where darkness increases LDR resistance and raises the voltage at `A0`. If wired in reverse (`LDR` to 5V, `10kΩ` to GND), flip `>` to `<`.

## How It Works
1. `analogRead(LDR)` reads light intensity from `0` to `1023` every `200 ms` and prints it to the Serial Monitor (`9600` baud).
2. If `ldrValue > 512` (dark), Pin 13 turns `HIGH` (LED ON); otherwise it turns `LOW` (LED OFF).

## Expected Serial Output (`9600` baud)
```text
LDR Value: 280
LDR Value: 745
```

