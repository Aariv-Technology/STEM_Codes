# Arduino 4-Key Piano (`7_ARDUINO_PIANO.ino`)

## Overview
A compact digital musical keyboard using four pushbuttons and a passive/piezo buzzer with `tone()`, capable of playing individual notes and multi-button combination notes spanning an octave (`C4` to `G5`).

## Components Required
- 1× Arduino Uno / Nano
- 4× Tactile Pushbuttons
- 1× Passive Piezo Buzzer (or 8Ω speaker via resistor)
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Button 1–4 | `D2`, `D3`, `D4`, `D5` | Other leg to `GND` (`INPUT_PULLUP`) |
| Buzzer (`+`) / (`-`) | `D8` / `GND` | Driven with `tone()` |

## Key & Note Frequency Mapping
| Buttons Pressed | Frequency (Hz) | Musical Note |
| :--- | :---: | :---: |
| `BTN1` | `262` | C4 |
| `BTN2` | `294` | D4 |
| `BTN3` | `330` | E4 |
| `BTN4` | `349` | F4 |
| `BTN1 + BTN2` | `392` | G4 |
| `BTN2 + BTN3` | `440` | A4 |
| `BTN3 + BTN4` | `494` | B4 |
| `BTN1 + BTN4` | `523` | C5 |
| `BTN1 + BTN2 + BTN3` | `587` | D5 |
| `BTN2 + BTN3 + BTN4` | `659` | E5 |
| All 4 (`BTN1–BTN4`) | `784` | G5 |

