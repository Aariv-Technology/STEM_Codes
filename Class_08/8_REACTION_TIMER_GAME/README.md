# Reaction Timer Game (`8_REACTION_TIMER_GAME.ino`)

## Overview
Tests human reflex speed using an **SSD1306 OLED**, **LED indicator**, and **pushbutton**. After a randomized delay, the LED lights up and the OLED displays `"GO!"`, timing how fast the player presses the button in seconds.

## Components Required
- 1× Arduino Uno / Nano
- 1× 0.96" SSD1306 I2C OLED (`0x3C`)
- 1× Tactile Pushbutton
- 1× LED + 1× 220Ω Resistor

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| OLED `SDA` / `SCL` | `A4` / `A5` | I2C (`0x3C`) |
| Pushbutton | `D2` & `GND` | `INPUT_PULLUP` |
| Signal LED (`+`) | `D13` | Via 220Ω resistor |

## Required Libraries
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## How to Play
1. Press the button when prompted **`Push button to start game`**.
2. Wait through **`Get Ready!`** → **`Get Set!`** and a random delay (`1–5 seconds`).
3. As soon as **`GO!`** appears and the LED turns ON, press the button as fast as possible to view your reaction time (e.g., `0.24 s`).

