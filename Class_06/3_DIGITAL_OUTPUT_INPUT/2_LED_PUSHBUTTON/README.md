# LED Pushbutton Control (`2_LED_PUSHBUTTON.ino`)

## Overview
Controls an LED using a tactile pushbutton wired with Arduino's internal pull-up resistor (`INPUT_PULLUP`), eliminating the need for an external pull-up/pull-down resistor.

## Components Required
- 1× Arduino Uno / Nano
- 1× Tactile Pushbutton
- 1× LED + 1× 220Ω Resistor
- Breadboard & jumper wires

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| LED Anode (`+`) | `D13` | Connect via 220Ω resistor |
| LED Cathode (`-`) | `GND` | — |
| Pushbutton Pin 1 | `D2` | Configured as `INPUT_PULLUP` |
| Pushbutton Pin 2 | `GND` | Reads `LOW` when pressed |

## How It Works
1. `INPUT_PULLUP` keeps Pin 2 `HIGH` internally when the button is unpressed.
2. Pressing the button connects Pin 2 to `GND`, so `digitalRead(BUTTON)` returns `LOW` and the sketch turns the LED `HIGH`.
3. Releasing the button returns Pin 2 to `HIGH`, turning the LED `LOW`.

## Troubleshooting
- **LED stays ON or doesn't respond:** Rotate the 4-pin pushbutton 90° or wire across diagonally opposite pins so the switch legs aren't permanently bridged.

