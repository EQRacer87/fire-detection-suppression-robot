# Planned Extensions

Ideas for taking this project further, in rough order of how easy they are to add to the current codebase.

## 1. Sensor debouncing / multi-sample confirmation
**Why:** a single noisy reading can currently trigger or clear "fire detected" state.
**How:** in `automaticFireControl()`, require N consecutive matching readings (e.g. 3 reads, 50ms apart) before flipping state, instead of acting on a single `digitalRead()`.

## 2. Reintroduce temperature-sensor fusion
**Why:** earlier versions (`archive/v1`, `archive/v2`) combined flame + temperature to cut down on false positives from sunlight or reflective surfaces. This was dropped when the project moved to the automatic/manual architecture — worth bringing back.
**How:** add an LM35 (or similar) on a free analog pin, read it alongside the flame sensor, and only treat fire as `FIRE_DETECTED` when both agree — same pattern as `archive/v1`'s `readTemperature()` + `fireConfirmed` logic.

## 3. WiFi alert push
**Why:** currently the only way to know a fire was detected is to be watching the Bluetooth terminal.
**How:** add WiFi (ESP32 supports both BT and WiFi), and on `FIRE_DETECTED`, POST a message to a simple webhook (e.g. a free IFTTT or ntfy.sh endpoint) to push a phone notification.

## 4. Survivor / motion detection
**Why:** noted as a scale-up idea in the original project pitch — extending the robot from "detect and suppress" toward "detect, suppress, and check the area."
**How:** add a PIR motion sensor or a small ultrasonic array, and log/report movement detected near the fire zone.

## 5. Closed-loop suppression confirmation
**Why:** right now the fan runs continuously while `FIRE_DETECTED` is true, but there's no explicit "confirmed extinguished" state or count.
**How:** track how many consecutive clear readings occur after the fan turns on, and report a distinct "FIRE OUT — CONFIRMED" message over Bluetooth once suppression is verified, rather than just toggling the fan on every loop.

## 6. Swap the fixed fan for a pump
**Why:** noted on the original project's pitch slides as a scale-up path — a fan works for small test flames, a water/CO2 pump would generalize better.
**How:** the fan control code (`fanOn()`/`fanOff()`) is already isolated in its own functions — swapping the actuator is mostly a hardware change plus adjusting the relay/driver logic, not a firmware rewrite.
