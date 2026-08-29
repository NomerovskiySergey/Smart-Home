# FEAT-008: Matrix keypad controller

## Status

`done`

## Intent and acceptance criteria

- [x] Add a separate `KeypadController` class that owns 4×4 matrix keypad scanning and does not require a dedicated power pin.
- [x] Configure keypad lines in this exact order: `R1=P7_4`, `R2=P7_3`, `R3=P7_2`, `R4=P7_1`, `C1=P10_1`, `C2=P10_2`, `C3=P10_3`, `C4=P10_4`.
- [x] Report the standard layout represented by the supplied image: `1 2 3 A`, `4 5 6 B`, `7 8 9 C`, `* 0 # D`.
- [x] Keep keypad polling non-blocking so gate motion and ultrasonic measurements continue every loop pass.
- [x] Disable the existing distance-display integration so `P7_4` is exclusively keypad `R1`.

## Scope

- Allowed paths: `SmartHome/KeypadController.h`, `SmartHome/KeypadController.cpp`, `SmartHome/SmartHome.ino`, optional build/test configuration only if a confirmed toolchain requires it.
- Explicit exclusions: application behavior triggered by keys; electrical rewiring; changes to the retained gate, climate, ventilation, curtain, status LED, and TFT-display behavior; deletion of unused distance-display source files.

## Explorer proposal

- Evidence:
  - `SmartHome/SmartHome.ino` is the firmware entry point and constructs hardware controllers in its anonymous namespace.
  - Existing controllers use matching `.h`/`.cpp` files with `begin()` and, where needed, non-blocking `update()` methods.
  - `SmartHome/SmartHome.ino` assigns `kDistanceDisplayLatchPin = 9;  // P7_4 / RCLK`.
  - The supplied keypad table assigns `R1` to `P7_4`; therefore R1 conflicts with the active distance-display latch line.
  - No build configuration, board target definition, NanitLib headers, keypad library, or test framework was found. The numeric mapping of `P7_1`–`P7_3` and `P10_1`–`P10_4` is unverified in this repository.
- Options and trade-offs:
  - Use a `Keypad`-library wrapper: concise and familiar but adds an unverified external dependency and still requires confirmed NanitLib macro availability.
  - Implement a small self-contained matrix scanner: avoids a new dependency and can preserve cooperative polling, but needs careful debounce and row/column scan logic.
  - Share `P7_4` with the distance-display latch: rejected. A keypad row scan would toggle the latch line and can corrupt the active display.
- Recommended decision:
  - Create a self-contained `KeypadController` with `begin()` and non-blocking `update()` methods plus `char takePressedKey()` (or equivalent one-event accessor). Pass four row pins and four column pins through its constructor so `SmartHome.ino` remains the single location for wiring assignments.
  - Define the key map inside the controller as `{ {'1','2','3','A'}, {'4','5','6','B'}, {'7','8','9','C'}, {'*','0','#','D'} }` and emit one debounced press event per physical press.
  - Reserve `P7_4` for keypad `R1` exactly as specified. Disable distance-display integration in `SmartHome.ino`: remove its include, pin constants, global instance, `begin()`, and `update()` call. Keep the unused `ShiftRegisterDistanceDisplay` files intact and do not substitute numeric pins for the unverified NanitLib macros.
- Risks:
  - `P7_4` is already actively driven by the distance display; connecting keypad R1 there as specified can cause key misreads and display corruption.
  - The project does not establish the board package that defines `P7_*`/`P10_*`; compilation cannot be guaranteed until the target configuration is supplied.
  - Matrix switch bounce can produce duplicate events without an explicit debounce policy.
  - The physical connector order is safety-critical: the supplied pin table, not the keypad label order, must drive the constructor order.

## Human decision

| Gate | Status | Date | Decision maker | Decision/rationale | Requested changes |
| --- | --- | --- | --- | --- | --- |
| Solution | approved | 2026-08-29 | User | Follow the provided keypad schema; use `P7_4` for keypad R1; disable the distance display. | Remove the distance-display integration from the sketch and retain `P7_4` for keypad R1. |
| Test design | approved | 2026-08-29 | User | Approved the keypad mapping, debounce, release/re-press, and disabled-display verification plan. | None. |
| Branch | approved | 2026-08-29 | User | Work on the current `main` branch. | Preserve unrelated existing changes. |
| Review resolution | pending |  |  |  |  |
| Commit | approved | 2026-08-29 | User | Commit and push the accepted feature. | Include only keypad implementation and Agentic Harness records; preserve unrelated deletion. |
| Acceptance | approved | 2026-08-29 | User | Accepted after passing hardware test. | None. |

## TDD test plan

- Failing tests to add or change:
  - A host-testable scan-state test, if a test harness is established, that verifies each row/column pair maps to the specified 16 characters.
  - A debounce test that holds a pressed matrix intersection across repeated `update()` calls and verifies only one event is emitted until release.
  - A release/re-press test verifying a new event is emitted only after a complete release.
  - A compile-level check that the sketch no longer constructs or services `ShiftRegisterDistanceDisplay`, so it cannot drive `P7_4`.
- Verification commands:
  - No authoritative command is available. Once the board package/toolchain is confirmed, compile the sketch with its documented command.
  - Hardware-only verification: press all 16 keys individually and confirm the emitted sequence; while doing so, verify gate motion and distance display refresh still operate.

## Review findings

| Priority | File | Finding | Required resolution |
| --- | --- | --- | --- |
| Resolved | `SmartHome/SmartHome.ino` | `P7_4` / pin 9 is reserved for keypad R1 but is currently the distance-display latch. | User authorized disabling the display; remove its sketch integration before keypad activation. |

No blocker, required, or suggestion findings from code review.

## Verification evidence

| Command | Result | Notes |
| --- | --- | --- |
| `rg -n --no-ignore 'Keypad|P7_|P10_|Nanit|NANIT' . -g '!**/.git/**' -g '!**/.agent-harness/**'` | Found only the existing `P7_4` distance-display assignment. | No keypad or NanitLib support is present in source. |
| `rg --files -g '!**/.git/**' -g '!**/.pio/**' -g '!**/.agent-harness/**'` | No build configuration or tests found. | Verification command remains unconfirmed. |
| `test -f SmartHome/KeypadController.h && test -f SmartHome/KeypadController.cpp && ! rg -q 'ShiftRegisterDistanceDisplay' SmartHome/SmartHome.ino` | Failed as expected before implementation. | No configured unit-test harness exists; this source contract captured the initially failing file/integration condition. |
| `git diff --check && test -f SmartHome/KeypadController.h && test -f SmartHome/KeypadController.cpp && ! rg -q 'ShiftRegisterDistanceDisplay' SmartHome/SmartHome.ino && rg -q 'kKeypadRow1Pin = P7_4' SmartHome/SmartHome.ino && rg -Fq "{'1', '2', '3', 'A'}" SmartHome/KeypadController.cpp && rg -Fq "{'*', '0', '#', 'D'}" SmartHome/KeypadController.cpp && rg -q 'keypad.update\\(\\)' SmartHome/SmartHome.ino && rg -q 'keypad.begin\\(\\)' SmartHome/SmartHome.ino` | Passed. | Confirms source structure, required P7_4 assignment, matrix layout endpoints, keypad lifecycle calls, and distance-display removal. |
| Independent source contract (same command above) | Passed. | Tester independently reran the available static checks. |
| Hardware-in-loop keypad test | Passed (user-reported). | Hardware, build toolchain, and NanitLib are not available in this workspace for independent reproduction. |
| Build/test command | Not run. | No build configuration, board target, NanitLib header source, or test runner exists in the repository. |

## Handoffs

| Stage | Status | Evidence | Next action |
| --- | --- | --- | --- |
| Explorer | complete | Separate-controller pattern, required matrix mapping, and P7_4 keypad reservation documented. | Solution approved; distance display is authorized for disablement; await test-design approval. |
| Test design | complete | User approved the specified keypad mapping, debounce, release/re-press, and disabled-display checks. | Await an explicit implementation request. |
| Implementer | complete | Added `KeypadController`, integrated ordered NanitLib macro pins, disabled distance-display integration, and passed source checks. | Independent review required. |
| Code reviewer | approved | Reviewed matrix scan, debounce, pin ownership, scope, and non-blocking loop behavior. No actionable findings. | Proceed to testing; hardware-in-loop validation remains required. |
| Tester | passed | Independently reran source contract; user reported passing hardware-in-loop test. | Await human feature acceptance. |
| Knowledge curator | complete | Updated architecture, conventions, and current context to reflect the accepted keypad module and disabled distance display. | Feature complete. |

## Knowledge updates

- Current context: cleared active feature and recorded accepted keypad work.
- Decision records: create an ADR only if the user approves a pin reassignment or library choice with lasting architectural impact.
- Architecture/conventions: updated for the accepted keypad module and disabled distance display.
