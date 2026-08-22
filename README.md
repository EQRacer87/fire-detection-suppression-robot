# Autonomous Fire Detection & Suppression Robot

An ESP32-based rover that autonomously detects an open flame and suppresses it, with a Bluetooth-controlled manual driving mode. Built as a team project for a Robotics & Embedded Systems class.

## What it does

- **Automatic mode:** continuously monitors a flame sensor. When fire is detected, the robot stops, sounds an alarm buzzer, and runs a fan to suppress the flame — repeating the check until no flame is detected.
- **Manual mode:** the robot can be driven forward/backward/left/right over Bluetooth from a phone, with manual override of the fan and buzzer.
- A single switch command (`A` / `M`) toggles between the two modes.

## Hardware

| Component | Role |
|---|---|
| ESP32 dev board | Main controller, runs the firmware, handles Bluetooth |
| Flame sensor (digital out) | Detects the presence of a flame (active-LOW) |
| L293D / L298N motor driver | Drives the two drive motors |
| DC fan | Suppression actuator — blows out the detected flame |
| Buzzer | Audible alarm when fire is detected |
| Bluetooth (via ESP32 built-in) | Manual drive commands + live status messages |

### Pin map (`firmware/fire_robot_final.ino`)

| Signal | GPIO |
|---|---|
| Motor IN1 | 25 |
| Motor IN2 | 26 |
| Motor IN3 | 27 |
| Motor IN4 | 14 |
| Flame sensor | 34 |
| Fan | 23 |
| Buzzer | 22 |

## How it works

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for the full control-flow diagram. In short: the main loop checks for an incoming Bluetooth command every cycle, and — only while in automatic mode — also polls the flame sensor and drives the fan/buzzer accordingly. Manual driving and automatic fire response are mutually exclusive by design, so the robot never tries to do both at once.

## Bluetooth commands

| Command | Effect |
|---|---|
| `A` | Switch to automatic (fire-detection) mode |
| `M` | Switch to manual (drive) mode |
| `F` / `B` / `L` / `R` | Drive forward / backward / left / right (manual mode only) |
| `S` | Stop the robot |
| `C` / `X` | Manually turn the fan on / off (manual mode only) |

Pair with the ESP32 over Bluetooth (device name `ESP32_FIRE_ROBOT 1`) using any generic Bluetooth serial controller app, and send the single-character commands above.

## Repository structure

```
firmware/
  fire_robot_final.ino          <- the current, working version (start here)
  archive/                      <- earlier development versions, kept for history
    v1_manual_temp_flame_fusion.ino
    v2_manual_temp_flame_fusion_repin.ino
    v3_manual_flame_only.ino
    v4_automatic_manual_mode_switch.ino
docs/
  ARCHITECTURE.md                <- control-flow / state diagram
  EXTENSIONS.md                  <- planned features and how to add them
```

## Development history

This project went through several iterations before landing on the current version:

1. **v1–v2** — manual Bluetooth driving, with fire confirmed by *both* a flame sensor and a temperature sensor (to reduce false positives from sunlight or reflections).
2. **v3** — simplified to flame-sensor-only detection.
3. **v4** — introduced the automatic/manual mode switch and a cleaner command protocol over Bluetooth.
4. **Final** — added the buzzer alarm on top of v4, and fixed a pin-configuration bug from the last draft.

## Known limitations

- Tested only against small, controlled flames (candle/lighter scale) — not validated against larger or fast-spreading fires.
- Fire "detection" is currently single-sensor (flame only) in the final version; the earlier temperature-fusion approach (v1/v2) was dropped for simplicity but could be reintroduced for fewer false positives.
- No persistent logging — all status is printed live over Serial/Bluetooth only.

## Team

Built by a 6-person team as part of a Robotics & Embedded Systems class project. [Add teammate names here.]

## License

[Add a license here if you want others to be able to reuse this — MIT is a common permissive choice for student projects.]
