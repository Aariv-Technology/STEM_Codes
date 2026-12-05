# Home Gas Safety System (`6_HOME_GAS_SAFETY_SYSTEM.ino`)

## Overview
A multi-action kitchen/home gas safety controller using an **MQ-2 gas sensor**, **ventilation window servo**, **appliance relay cutoff**, **manual pushbutton**, **buzzer**, and **Red/Green status LEDs**.

## Components Required
- 1× Arduino Uno / Nano
- 1× MQ-2 Gas Sensor Module
- 1× 1-Channel 5V Relay Module (Active-LOW)
- 1× SG90 Servo Motor (window actuator)
- 1× Active Buzzer
- 1× Green LED + 1× Red LED + 2× 220Ω Resistors
- 1× Tactile Pushbutton

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| MQ-2 `AO` | `A0` | Threshold: `350` |
| Relay `IN` | `D7` | Active-LOW (`LOW` = ON, `HIGH` = OFF) |
| Buzzer (`+`) | `D8` | — |
| Green LED / Red LED | `D4` / `D5` | Via 220Ω resistors |
| Window Servo | `D6` | `0°` = Closed, `90°` = Open |
| Manual Relay Button | `D2` & `GND` | `INPUT_PULLUP` |

## Required Libraries
- `Servo` (built-in)

## How It Works
- **Normal (`gasValue <= 350`):** Green LED ON, buzzer OFF, window closed (`0°`), pushbutton toggles the relay ON/OFF safely.
- **Gas Leak (`gasValue > 350`):** Red LED & buzzer ON, window servo opens (`90°`) to ventilate, and relay is **forced OFF** (`HIGH`) as an electrical safety cutoff.

