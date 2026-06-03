## Why

The StairLightPi usermod has no debug output, making it impossible to diagnose why the animation doesn't start even when `enabled=true`, LDR reports `Dark`/`Stable`, and the trigger pins are wired correctly. DEBUG_PRINTF/DEBUG_PRINTLN statements are needed across the key functions to trace trigger detection, debounce timing, LDR threshold comparisons, and state machine transitions — without requiring a serial connection to the device.

## What Changes

- Add `DEBUG_PRINTLN` statements to `loop()` on each iteration showing current state, enabled flag, trigger flags, and LDR status
- Add `DEBUG_PRINTLN` statements to `updateTriggers()` showing raw pin reads, debounce state, and when trigger fired flags are set
- Add `DEBUG_PRINTLN` statements to `processStateMachine()` on every state transition with the trigger condition and direction
- Add `DEBUG_PRINTLN` statements to `readLDR()` showing raw ADC value, smoothed value, threshold comparison, and dark/stable state changes
- Conditional on `#ifdef WLED_DEBUG` so debug output costs nothing in release builds

## Capabilities

### New Capabilities
- `debug-output`: Runtime DEBUG_PRINTF/DEBUG_PRINTLN instrumentation across all major StairLightPi usermod functions — loop, trigger detection, LDR, and state machine — gated by `WLED_DEBUG`

### Modified Capabilities
*(none)*

## Impact

- Only file changed: `usermods/StairLightPi/usermod_StairLightPi.h`
- All debug output is behind `#ifdef WLED_DEBUG` — zero code size or performance impact in release builds
- No API, config, or behavior changes
