## 1. Sensor and Trigger Debug Output

- [x] 1.1 Add `#ifdef WLED_DEBUG` guarded `DEBUG_PRINTLN` to `readLDR()` — print raw ADC, smoothed, threshold +/- hyst, isDark, isStable, stableCount every ~1s (throttled) and immediately on dark/stable state changes
- [x] 1.2 Add `#ifdef WLED_DEBUG` guarded `DEBUG_PRINTLN` to `updateTriggers()` — print on raw pin level change, on debounce pass, and on fire flag set (top/bottom)

## 2. State Machine Debug Output

- [x] 2.1 Add `#ifdef WLED_DEBUG` guarded `DEBUG_PRINTLN` on every state transition in `processStateMachine()` — show old state → new state, the trigger or condition that caused the transition, and key variables (currentStep, interruptCount, allLitTime)
- [x] 2.2 Add `#ifdef WLED_DEBUG` guarded per-iteration summary in `loop()` — single line with state, enabled, top/bottom trigger flags, isDark, isStable, interruptCount

## 3. Build Verification

- [x] 3.1 Run `pio run -e esp32dev` to verify release build compiles without debug output
- [x] 3.2 Build with `WLED_DEBUG` to verify debug output compiles cleanly (e.g., `pio run -e esp32dev --build-flags "-D WLED_DEBUG"` or add flag temporarily)
