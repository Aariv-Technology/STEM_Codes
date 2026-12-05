# Arduino Solar Panel Alignment System (`3_SOLAR_PANEL_ALIGNMENT_SYSTEM.ino`)

## Overview
A single-axis automatic solar tracker that compares light intensity across two **LDR (Light Dependent Resistor)** sensors mounted on opposite edges of a solar panel and rotates a **servo motor** toward the brighter side until aligned within a `±30` deadband tolerance.

## Components Required
- 1× Arduino Uno / Nano
- 2× LDR (Photoresistors) — Left and Right
- 2× 10kΩ Resistors (voltage dividers)
- 1× SG90 / MG90S Servo Motor
- Mini Solar Panel + Cardboard/3D-printed mount with light divider baffle

## Wiring / Pinout
| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Left LDR Divider | `A0` | `5V — [LDR] — A0 — [10kΩ] — GND` (higher reading = brighter) |
| Right LDR Divider | `A1` | `5V — [LDR] — A1 — [10kΩ] — GND` (higher reading = brighter) |
| Servo Signal | `D9` | PWM control (`0°–180°`, starts at `90°`) |
| Servo `VCC` / `GND` | `5V` / `GND` | — |

## Required Libraries
- `Servo` (built-in)

## How It Works
1. Starts centered at `servoPos = 90°`.
2. Reads `leftValue` (`A0`) and `rightValue` (`A1`) and computes `difference = leftValue - rightValue`.
3. If `abs(difference) > tolerance` (`30`):
   - `difference > 0` (Left LDR brighter) → decreases `servoPos` by `stepSize` (`1°`), clamped at `0°`.
   - `difference < 0` (Right LDR brighter) → increases `servoPos` by `stepSize` (`1°`), clamped at `180°`.
4. Logs `Left`, `Right`, and `Diff` to Serial Monitor (`9600` baud).

> [!TIP]
> If the panel turns *away* from the light source during testing, either swap `A0` and `A1` or reverse the `servoPos -= stepSize` / `+= stepSize` direction for your physical servo mounting orientation.

