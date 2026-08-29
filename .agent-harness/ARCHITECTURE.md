# Architecture

Status: Accepted 2026-08-29.

## System map

`SmartHome/SmartHome.ino` is the Arduino entry point. It creates the hardware controllers, initializes enabled controllers in `setup()`, and advances the cooperative event loop in `loop()`.

The current active control path is:

`UltrasonicSensor` → distance validity/value → `DisplayController`, gate threshold decisions → `GateController` and `StatusLed`; `KeypadController` is polled independently for key-press events.

- `UltrasonicSensor` is a non-blocking, state-machine-based HC-SR04-style measurement driver.
- `GateController` wraps `AccelStepper` and must receive `update()` on every loop pass so motion can progress.
- `DisplayController` manages an ST7735 TFT and rate-limits redraws to every two seconds.
- `StatusLed` provides a simple digital-output status indication.
- `KeypadController` scans a 4×4 matrix without a dedicated power pin, debounces press events, and exposes them through `takePressedKey()`.
- The `ShiftRegisterDistanceDisplay` sources remain in the repository but are not included, initialized, or updated by the active sketch. Its former latch pin `P7_4` is reserved for keypad R1.
- `ClimateSensors` samples a DHT11, gas sensor, and LDR. It is initialized and updated, but its readings do not currently drive active outputs.
- `VentilationController` implements threshold/hysteresis control for a DC motor. It is presently disabled in the sketch.
- `CurtainController` drives a servo from LDR brightness. It is presently disabled in the sketch.

External library boundaries are Arduino core APIs plus DHT, Servo, AccelStepper, Adafruit GFX/ST7735, and DIYables 4-digit 7-segment display libraries.

## Invariants

- The main loop must remain cooperative: controller updates must not introduce blocking delays.
- Call `GateController::update()` on every loop pass after issuing gate targets.
- Call `KeypadController::update()` on every loop pass to service keypad scanning and debounce.
- Preserve the gate safety hysteresis: open at or below 30 cm and close at or above 35 cm, unless hardware behavior is deliberately retuned.
- The gate position assumes startup begins physically closed; the step count and motor tuning require hardware validation.
- Do not use invalid ultrasonic or DHT readings to make control decisions or present readings as valid.
- Preserve the keypad line order: `R1=P7_4`, `R2=P7_3`, `R3=P7_2`, `R4=P7_1`, `C1=P10_1`, `C2=P10_2`, `C3=P10_3`, `C4=P10_4`.
