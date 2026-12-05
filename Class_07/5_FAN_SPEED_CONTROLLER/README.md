# Fan Speed Controller (`5_FAN_SPEED_CONTROLLER.ino`)

## Overview
Cycles a DC fan motor through 4 PWM speed levels (`0`, `100`, `180`, `255`) on each debounced pushbutton press using an **L298N** (or L293D) motor driver channel.

## Components Required
- 1× Arduino Uno / Nano
- 1× L298N Motor Driver
- 1× DC Motor with Fan Blade
- 1× Tactile Pushbutton
- External DC Motor Power Supply (6V–12V)

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Pushbutton | `D2` & `GND` | Configured with `INPUT_PULLUP` |
| L298N `ENA` | `D9` (`~PWM`) | Remove `ENA` 5V jumper first! |
| L298N `IN1` | `D7` | Set `HIGH` (fixed direction) |
| L298N `IN2` | `D8` | Set `LOW` |

## How It Works
1. `speeds[] = {0, 100, 180, 255}` holds four 8-bit PWM duty cycles.
2. Each debounced button press increments `step = (step + 1) % 4`, updates `analogWrite(ENA, speeds[step])`, and waits for release so one press advances only one speed step.

