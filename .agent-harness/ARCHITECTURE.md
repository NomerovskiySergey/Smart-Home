# Architecture

Status: Accepted by user on 2026-10-08 (hybrid refresh). Hardware behavior has not been independently tested.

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
- `ClimateSensors` samples a DHT11, gas sensor, and LDR. It is initialized and updated; humidity is passed to the TFT, while gas and brightness do not drive active outputs.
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

## Refresh findings

Findings below accepted by user on 2026-10-08 as source-scan observations. Evidence: `SmartHome/SmartHome.ino`, `DisplayController.cpp`, and `KeypadController.cpp`.

- The sketch passes ultrasonic distance into the TFT temperature parameter and humidity as its second value. The TFT still labels the first value `Temp` in C and reports `DHT11 read error` based on ultrasonic validity; humidity validity is not checked at this call site.
- Keypad polling is active, but the sketch never calls `takePressedKey()`; no key-triggered application behavior is integrated.
- Disabled controllers are still included/constructed, and the retained distance-display `.cpp` includes its external library. Disabled runtime integration does not establish that those dependencies can be omitted from compilation.
- Target board, board package, library versions, and the source of `P7_*` / `P10_*` macros are not established by repository configuration.
