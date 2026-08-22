# Architecture

The robot runs a single control loop that checks two things every cycle: whether a new Bluetooth command has arrived, and — only if the robot is in automatic mode — whether a flame is currently detected.

## High-level flow

```mermaid
flowchart TD
    Start([Power on / setup]) --> Loop[Main loop]

    Loop --> BTCheck{Bluetooth<br/>command received?}
    BTCheck -- yes --> Process[processCommand]
    BTCheck -- no --> ModeCheck
    Process --> ModeCheck{automaticMode?}

    ModeCheck -- true --> AutoControl[automaticFireControl]
    ModeCheck -- false --> Delay[Wait 200ms]

    AutoControl --> ReadFlame[Read flame sensor]
    ReadFlame --> FireCheck{Fire detected?}
    FireCheck -- yes --> Suppress[Stop motors<br/>Fan ON<br/>Buzzer ON]
    FireCheck -- no --> Clear[Stop motors<br/>Fan OFF<br/>Buzzer OFF]
    Suppress --> Delay
    Clear --> Delay

    Delay --> Loop
```

## Command handling (manual mode)

```mermaid
flowchart LR
    Cmd[Bluetooth command] --> Switch{Command}
    Switch -- A --> SetAuto[automaticMode = true]
    Switch -- M --> SetManual[automaticMode = false<br/>fan/buzzer off]
    Switch -- F/B/L/R --> Drive[Drive motors<br/>only if NOT in automatic mode]
    Switch -- S --> Stop[Stop motors]
    Switch -- C/X --> ManualFan[Manual fan on/off<br/>only if NOT in automatic mode]
```

## Why manual and automatic are mutually exclusive

Driving commands (`F`/`B`/`L`/`R`) and manual fan controls (`C`/`X`) are gated behind `!automaticMode`. This is a deliberate safety choice: once the robot is in automatic mode, a stray Bluetooth command can't accidentally drive it into a fire or override the suppression response. To regain manual control, you have to explicitly send `M` first.

## Sensor logic

The flame sensor used here outputs **active-LOW** (`FIRE_DETECTED` is defined as `LOW`), so `digitalRead(FLAME_SENSOR) == LOW` means a flame is currently in view of the sensor. There's no debouncing or multi-sample averaging in the current version — every loop iteration (roughly every 200ms) is treated as an independent reading. This is the main place a false-positive/false-negative issue would show up if the sensor is noisy; see `docs/EXTENSIONS.md` for how to harden this.
