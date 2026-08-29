# Smart Home Arduino Project Context

## Purpose

Modular Arduino-based smart-home project. Each functional module is implemented
as an independent C++ class and coordinated by a single main `.ino` sketch.

## Project Structure

- `Smart-Home.ino` — application entry point; creates and runs modules.
- `<ModuleName>.h` / `<ModuleName>.cpp` — one self-contained class per module.

## Module Convention

Each module should expose, where applicable:

- `begin()` for hardware and library initialization.
- `update()` for non-blocking work called from the main `loop()`.

Modules should remain loosely coupled. Any shared configuration, data flow, or
dependency between modules will be explicitly recorded here.

## Hardware and Build Environment

- Board: NANIT v3.1, based on an ATmega2560 (Arduino Mega compatible).
- Operating voltage: 5 V.
- MCU resources: 54 digital I/O, 14 PWM outputs, 16 analog inputs, 256 KB Flash, 8 KB SRAM.
- Arduino framework / IDE version: _To be specified_
- Required libraries: `DHT sensor library` (Adafruit), `Adafruit Unified Sensor`, `Adafruit GFX Library`, `Adafruit ST7735 and ST7789 Library`, `DIYables_4Digit7Segment_74HC595`, and `AccelStepper`.
- Power warning: the connector supply voltage equals the battery supply voltage; do not assume a regulated 5 V supply on external power contacts.

## Board Pin Map

### Built-in hardware (reserve unless a module explicitly owns it)

| Function | Arduino Mega pin(s) |
| --- | --- |
| TFT display (SPI) | CS D48, reset D37, DC D49, backlight D4, SCK D52, MOSI D51 |
| Motor driver | enable D40; motor 1: D7/D8; motor 2: D11/D12 |
| On-board button | D3 (`INT1`) |
| I2C bus | SCL D21 and SDA D20; both marked with pull-ups |

### Expansion connectors

| Connector | Pins |
| --- | --- |
| P1 | A7, A6, D8 (motor 1B PWM output), D7 (motor 1A PWM output) |
| P2 | A10, A9, D42, A8 |
| P3 | PE6 (as labelled on the board diagram), D25, D30, D31 |
| P4 | A11, D44 PWM, D45 PWM, D46 PWM |
| P5 | D2 (PWM / `INT0`), A1, A12, D33 |
| P6 | D23, A14, A13, D22 |
| P7 | A3, A4, D28, D9 PWM |
| P8 | TX0, RX0, D5 PWM, reset |
| P9 | D21 / SCL, D20 / SDA, D19 / `INT4`, D10 PWM |
| P10 | A2, A0, D24, D6 PWM |
| P11 | TX3, RX3, D43, D32 |
| P12 | D36, D34, D12 (motor 2B PWM output), D11 (motor 2A PWM output) |

### Pin-use Rules

- Treat TFT, motor-driver, and button pins as reserved until the owning module is defined.
- P1 pins D7/D8 and P12 pins D11/D12 are electrically connected to motor-driver outputs; do not connect general-purpose peripherals there.
- Do not use TX0/RX0 for a module that must coexist with serial upload/debugging.
- Prefer P9 for I2C peripherals and P5 D2 / P9 D19 only when an interrupt is required.

## Port 9: Distance Display Setup

Port 9 connects an HC-SR04 ultrasonic sensor and a four-digit display driven by 74HC595 shift registers.

| Component signal | NanitLib macro | Physical pin |
| --- | --- | --- |
| 74HC595 SCLK | `P9_1` | D21 / SCL |
| 74HC595 DIO | `P9_2` | D20 / SDA |
| 74HC595 RCLK (latch) | `P7_4` | D9 / PWM |
| HC-SR04 Trig | `P9_3` | D19 / `INT4` |
| HC-SR04 Echo | `P9_4` | D10 / PWM |

### Wiring Constraints

- Connect 74HC595 SCLK to `P9_1`, DIO to `P9_2`, and RCLK/latch to `P7_4`; do not swap these signals.
- P9_1/P9_2 share the board's I2C pins. The display uses a separate three-wire protocol, so do not use a separate I2C peripheral on P9 while this display is connected.
- The 74HC595 display shows the latest valid HC-SR04 distance in centimeters, or `----` for an invalid reading.

## Port 2: Stepper Motor Setup

Port 2 is dedicated to the four control inputs of the stepper motor driver.

| Stepper driver input | NanitLib macro | Physical pin |
| --- | --- | --- |
| IN1 | `P2_1` | A10 |
| IN2 | `P2_2` | A9 |
| IN3 | `P2_3` | D42 |
| IN4 | `P2_4` | A8 |

### Wiring Constraints

- Connect driver inputs strictly in the IN1 → P2_1 through IN4 → P2_4 order.
- Reserve all Port 2 pins for this stepper motor and its driver.
- The stepper opens the gate when the measured distance is 30 cm or less. It does not close automatically.

## Port 3: Red LED Setup

Port 3 uses one output channel for a red indicator LED.

| Component | NanitLib macro | Physical pin |
| --- | --- | --- |
| Red LED | `P3_2` | D25 |

### Wiring Constraints

- Solder one 220 Ω resistor in series with the LED before connecting it to the board.
- Use a red wire from `P3_2` to the red LED anode; connect its cathode to shared ground.
- `P3_1`, `P3_3`, and `P3_4` are not part of this circuit and remain available for later modules.
- The red LED turns on when an obstacle commands the gate to open.

## Distance-Activated Gate Logic

### Required trigger

- Measure distance with the HC-SR04.
- Display the latest valid measured distance on the four-digit 74HC595 display in centimeters.
- When an obstacle is detected at 30 cm or less, command the stepper motor to open the gate and turn on the red LED.

### Ultrasonic Measurement Approach

- Use a non-blocking state machine in the module's `update()` method: emit a 10 μs trigger pulse, wait for the Echo rising edge, then wait for the falling edge or timeout.
- Schedule measurements at a fixed interval (initial recommendation: every 100 ms). This avoids blocking sensor, display, and stepper updates.
- Calculate distance in centimeters from the Echo pulse duration: `durationUs / 58`.
- Treat an Echo timeout as an invalid reading, not as a nearby obstacle.
- Show the whole-number distance on the 74HC595 display; show `----` for an invalid or timed-out measurement.

### Interrupt Decision

- P9_3 / D19 is the HC-SR04 Trig **output**, so its `INT4` external-interrupt capability is not usable for measuring Echo.
- P9_4 / D10 is the Echo input. It is not supported by Arduino's standard `attachInterrupt()` on the Mega, but it has a lower-level pin-change interrupt (`PCINT4`).
- Do not use a pin-change interrupt for the first version. The non-blocking state machine is simpler, portable, and sufficient for HC-SR04 measurement while the stepper runs.
- A later version may use a D10 pin-change ISR only if measurements prove unreliable. Such an ISR must only capture timestamps; it must not move the stepper, update the display, or print to Serial.

### Implemented Initial Gate Settings

| Setting | Value | Notes |
| --- | --- | --- |
| Gate open distance | 30 cm | A valid distance at or below this value opens the gate. |
| Gate close distance | 35 cm | A valid distance at or above this value closes the gate. |
| HC-SR04 sampling interval | 100 ms | Non-blocking measurement cycle. |
| Gate open target | 1,024 half-steps | Initial value; tune to the installed mechanism. |
| Stepper maximum speed | 600 steps/s | Initial value; reduce if the motor stalls. |
| Stepper acceleration | 300 steps/s² | Initial value; reduce if the mechanism jerks. |

- The gate position counter starts at zero, assuming the gate is physically closed at startup.
- A valid reading at or below 30 cm opens the gate and turns on the red LED. A valid reading at or above 35 cm closes the gate and turns off the LED.
- The 30–35 cm band is hysteresis: it preserves the previous gate target and prevents rapid reversing near the obstacle threshold.

### Gate Safety Items Still Required

- Define how far the stepper must move to fully open the gate (steps or degrees).
- Add a physical open-limit switch or a repeatable homing procedure before treating the position as reliable.

## Modules

| Module | Responsibility | Status | Notes |
| --- | --- | --- | --- |
| `VentilationController` | Run the ventilation DC motor when MQ-7 gas reading reaches the configured critical threshold. | Implemented | Motor 1 on Port 1. |
| `CurtainController` | Open curtains in bright conditions and close them in darkness. | Implemented | Servo on Port 1; LDR is a two-state digital input. |
| `ClimateSensors` | Read DHT11 temperature/humidity, MQ-7 gas level, and LDR state. | Implemented | Non-blocking; DHT11 is read every 2 seconds and gas readings are averaged. |
| `DisplayController` | Show current DHT11 temperature and humidity on the built-in TFT. | Implemented | Uses the standard Adafruit ST7735 driver and NANIT SPI pins. |
| `UltrasonicSensor` | Measure HC-SR04 distance without blocking the main loop. | Implemented | Port 9; measures every 100 ms. |
| `ShiftRegisterDistanceDisplay` | Display HC-SR04 distance in centimeters. | Implemented | 74HC595 display; P9_1/P9_2 and P7_4; displays `----` for an invalid reading. |
| `GateController` | Open the gate using the Port 2 stepper motor. | Implemented | Opens once; no automatic close behavior. |
| `StatusLed` | Control the Port 3 red obstacle indicator. | Implemented | Turns on when the gate is commanded to open. |

## First-System Behavior Specification

### Connected hardware

| Component | Connector / macro | Physical pin | I/O mode |
| --- | --- | --- | --- |
| Curtain servo signal | P1_1 | A7 | Servo PWM signal |
| Ventilation DC motor A | P1_4 / `MOTOR1_A` | D7 | Motor-driver output |
| Ventilation DC motor B | P1_3 / `MOTOR1_B` | D8 | Motor-driver output |
| DHT11 | P6_1 | D23 | Digital |
| MQ-7 gas sensor | P6_2 | A14 | Analog input |
| LDR light sensor | P6_3 | A13 | Digital input |

### Required behavior

- Run the ventilation motor while the MQ-7 reading is at or above a configurable critical ADC threshold; stop it otherwise.
- Use the LDR digital state to open curtains when bright and close them when dark.
- Read DHT11 temperature and humidity periodically and display the latest valid values on the built-in TFT.
- The DC motor polarity is not important for this project, so ventilation needs only on/off control.
- No sensor calibration is required. The LDR is a binary bright/dark input.

### Approved Initial Settings

| Setting | Value | Behavior |
| --- | --- | --- |
| MQ-7 clean-air baseline | 592 ADC counts | Measured after 10 minutes of warm-up. |
| MQ-7 ventilation on threshold | 700 ADC counts | Start ventilation at or above this reading. |
| MQ-7 ventilation off threshold | 650 ADC counts | Stop ventilation at or below this reading; provides 50-count hysteresis. |
| Curtain open angle | 100° | Initial bright-condition target. |
| Curtain closed angle | 0° | Initial dark-condition target; adjust or swap with open angle if the installed servo direction is reversed. |

### Values still to be chosen during implementation

- LDR logic level mapping: whether `HIGH` means bright or dark after the module is connected.

### Implementation Decisions

- The built-in 128×160 SPI display is driven directly with Adafruit ST7735, using the board-assigned CS D48, DC D49, reset D37, hardware SPI SCK D52/MOSI D51, and backlight D4.
- The first hardware test must confirm LDR polarity. The sketch presently assumes `HIGH` means bright; change `kBrightLdrLevel` in `SmartHome.ino` to `LOW` if needed.
- MQ-7 readings are averaged over eight samples (100 ms apart) before ventilation control.

## Decisions and Assumptions

- Use non-blocking timing (`millis()`) unless a module requirement explicitly permits blocking behavior.
- Follow the reusable `arduino-cpp-practices` skill: small module APIs, explicit configuration, predictable memory use, and hardware-safe initialization.
- Use one leading underscore for private class data members (for example, `_gasPin`); do not use trailing underscores.
- Store module-specific requirements and any changes to these decisions in this file.

## Change Log

- 2026-07-21 — Project context document created.
- 2026-07-21 — Adopted the `arduino-cpp-practices` coding standard for all firmware modules.
- 2026-07-21 — Recorded NANIT v3.1 / ATmega2560 board pinout from the supplied diagrams.
- 2026-07-21 — Recorded ventilation, curtain, sensor, and display behavior plus Port 1/Port 6 wiring.
- 2026-07-21 — Approved initial curtain angles (100° open / 0° closed).
- 2026-07-21 — Implemented the first smart-home firmware modules and main sketch.
- 2026-07-26 — Set MQ-7 thresholds to 700 on / 650 off from a 592 clean-air baseline measured after 10 minutes of warm-up.
- 2026-07-26 — Adopted leading-underscore names for private C++ data members.
- 2026-07-30 — Recorded Port 9 HC-SR04 and 74HC595 display wiring; reserved P9_1/P9_2 and P7_4 for the distance-display setup.
- 2026-07-30 — Recorded Port 2 stepper-driver wiring; reserved all P2 pins for the stepper motor.
- 2026-07-30 — Replaced the Port 3 traffic-light plan with one red indicator LED on P3_2.
- 2026-07-30 — Defined distance-activated gate behavior and selected a non-blocking HC-SR04 measurement approach instead of interrupts for the first version.
- 2026-07-30 — Added 74HC595 display of the HC-SR04 distance in centimeters.
- 2026-07-30 — Implemented non-blocking HC-SR04 measurement, 74HC595 distance display, Port 2 stepper gate opening, and Port 3 red obstacle indicator.
- 2026-08-02 — Replaced the incompatible TM1637 driver with a 74HC595 display driver; assigned P7_4 / D9 as RCLK latch.
