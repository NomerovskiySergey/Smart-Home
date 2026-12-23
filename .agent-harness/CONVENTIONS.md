# Conventions

Status: Accepted by user on 2026-10-08 (hybrid refresh). Hardware behavior has not been independently tested.

## Code style

- Arduino firmware is written in C++ with one class per hardware-oriented controller, declared in a `.h` file and implemented in the matching `.cpp` file.
- `SmartHome.ino` owns pin assignments, tuning constants, controller construction, and orchestration.
- Use `constexpr` constants for fixed pins, timing, thresholds, and configuration.
- Use `uint8_t`, `uint16_t`, and `uint32_t` for hardware values and timings where appropriate.
- Keep controller APIs small: `begin()` initializes hardware and `update()` advances periodic or non-blocking work.
- For matrix inputs, use `INPUT_PULLUP` columns, scan one row at a time, debounce with wraparound-safe `millis()` subtraction, and expose a consumed event through a small accessor.
- Prefix private fields with `_`; use lower camel case for methods and variables; use `k`-prefixed constants in the sketch.
- Prefer Arduino `F()` strings and fixed-size buffers for display text to limit dynamic allocation.
- Preserve non-blocking state machines and `millis()`/`micros()` scheduling; avoid `delay()` in normal operation.

## Testing

No test framework, build configuration, package manager, or authoritative verification commands were found in the repository. All format, lint, build, type-check, and test commands remain unconfirmed.

Hardware-dependent behavior should be verified on the target board, especially pin mappings, motor direction, gate travel limits, sensor thresholds, and display wiring.
