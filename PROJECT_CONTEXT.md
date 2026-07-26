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
- Required libraries: `DHT sensor library` (Adafruit), `Adafruit Unified Sensor`, `Adafruit GFX Library`, and `Adafruit ST7735 and ST7789 Library`.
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

## Modules

| Module | Responsibility | Status | Notes |
| --- | --- | --- | --- |
| `VentilationController` | Run the ventilation DC motor when MQ-7 gas reading reaches the configured critical threshold. | Implemented | Motor 1 on Port 1. |
| `CurtainController` | Open curtains in bright conditions and close them in darkness. | Implemented | Servo on Port 1; LDR is a two-state digital input. |
| `ClimateSensors` | Read DHT11 temperature/humidity, MQ-7 gas level, and LDR state. | Implemented | Non-blocking; DHT11 is read every 2 seconds and gas readings are averaged. |
| `DisplayController` | Show current DHT11 temperature and humidity on the built-in TFT. | Implemented | Uses the standard Adafruit ST7735 driver and NANIT SPI pins. |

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
