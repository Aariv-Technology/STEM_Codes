# 7-Segment Digit Counter (`3_SEVEN_SEGMENT_COUNTER.ino`)

## Overview
Displays digits `0` through `9` sequentially every second on a **Common Cathode** single-digit 7-segment LED display using a 2D boolean lookup table.

## Components Required
- 1× Arduino Uno / Nano
- 1× Common Cathode 7-Segment Display
- 7× 220Ω Resistors (one per segment `a`–`g`)
- Breadboard & jumper wires

## Wiring / Pinout
| Segment | Arduino Pin | Notes |
| :---: | :---: | :--- |
| `a` | `D2` | Connect via 220Ω resistor |
| `b` | `D3` | Connect via 220Ω resistor |
| `c` | `D4` | Connect via 220Ω resistor |
| `d` | `D5` | Connect via 220Ω resistor |
| `e` | `D6` | Connect via 220Ω resistor |
| `f` | `D7` | Connect via 220Ω resistor |
| `g` | `D8` | Connect via 220Ω resistor |
| `COM` | `GND` | Common Cathode |

> [!NOTE]
> If using a **Common Anode** display instead, tie `COM` to `5V` and invert `digits[digit][i]` (`!digits[digit][i]`) in `displayDigit()`.

## How It Works
The `digits[10][7]` lookup table stores ON/OFF states for segments `a–g` for each digit `0–9`. `loop()` iterates `0..9`, displaying each digit for `1000 ms`.

