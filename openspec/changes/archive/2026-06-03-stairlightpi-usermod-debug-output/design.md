## Context

The StairLightPi usermod (`usermods/StairLightPi/usermod_StairLightPi.h`) implements a state machine for stair lighting with PIR triggers and LDR ambient sensing. It has zero debug output today. When `enabled=true`, LDR reports `Dark` + `Stable`, and triggers are wired, but the animation doesn't start, there is no way to tell which condition in the state machine is failing — whether triggers are detected, debounced, acknowledged, or whether the LDR threshold or stability gate is blocking transitions.

## Goals / Non-Goals

**Goals:**
- Add `DEBUG_PRINTLN` / `DEBUG_PRINTF` to `loop()` showing per-iteration state summary
- Add `DEBUG_PRINTLN` to `updateTriggers()` showing raw GPIO reads, debounce, and fire flags
- Add `DEBUG_PRINTLN` to `readLDR()` showing raw ADC, smoothed value, thresholds, dark/stable transitions
- Add `DEBUG_PRINTLN` to `processStateMachine()` on every state transition with the trigger source
- Gate all debug output behind `#ifdef WLED_DEBUG` for zero overhead in release builds

**Non-Goals:**
- No changes to state machine logic, timing, or behavior
- No new config parameters or APIs
- No debug output in release builds

## Decisions

1. **Macro choice: `DEBUG_PRINTLN` over `DEBUG_PRINTF`** — `DEBUG_PRINTLN` is simpler and more widely used across WLED usermods (audioreactive, etc.). Use `DEBUG_PRINTLN` for simple strings and `DEBUG_PRINTF` only for formatted multi-value output.

2. **Guard: `#ifdef WLED_DEBUG`** — standard WLED pattern. When building with `-D WLED_DEBUG` in `build_flags`, debug output prints to Serial (already initialized in WLED's main boot sequence).

3. **Prefix pattern: `[StairLightPi]`** — consistent prefix `DEBUG_PRINTLN(F("[StairLightPi] ..."))` so output is easily grepable when multiple usermods are active.

4. **Throttling LDR debug output** — LDR reads happen at up to 10 Hz. Add a print throttling counter so LDR values are only printed every ~1s to avoid flooding Serial output while still showing trends.

5. **State machine transitions only on change** — state transitions print unconditionally (they are rare). Per-iteration state prints use a separate mechanism to print only when the state changes, avoiding continuous spam.

## Risks / Trade-offs

- **[Serial flood]** In `WLED_DEBUG` mode with fast loop cycles (>50 Hz), DEBUG_PRINTLN in `loop()` could flood Serial at 115200 baud. Mitigation: only print on state changes, and throttle LDR output.
- **[Ordering confusion]** All debug output goes to the same Serial stream as other WLED debug messages. Mitigation: `[StairLightPi]` prefix makes filtering reliable.
- **[No runtime enable/disable]** Debug output requires a firmware rebuild with `WLED_DEBUG`. This is an acceptable trade-off for simplicity.
