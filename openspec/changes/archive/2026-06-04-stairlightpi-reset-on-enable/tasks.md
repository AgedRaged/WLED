## 1. Add state tracking member and reset method

- [x] 1.1 Add private member `bool _wasEnabled = true;` (initialized to true to prevent false first-boot reset)
- [x] 1.2 Add private method `void resetStateMachine()` that comprehensively clears all state:
    - Fade arrays: `_fadeBrightness[32]`, `_fadeTarget[32]`, `_fadeFrom[32]`, `_fadeStart[32]` → all 0
    - Counters: `_interruptCount = 0`
    - Step tracking: `_currentStep = -1`, `_stepStartTime = 0`
    - All-lit timer: `_allLitTime = 0`
    - Trigger flags: `_topTriggerFired = false`, `_bottomTriggerFired = false`
    - State: `_state = ST_INIT`, `_stateStart = millis()`

## 2. Implement edge detection in loop()

- [x] 2.1 At top of `loop()`, before the existing `if (!enabled) return;`:
    - When `!enabled`: set `_wasEnabled = false` and return
    - When `enabled && !_wasEnabled`: call `resetStateMachine()` then `_wasEnabled = true`
- [x] 2.2 Ensure normal loop body (readLDR, updateTriggers, processStateMachine, processFades) runs after reset in same iteration

## 3. Verify

- [x] 3.1 Mental trace: boot → first loop → no false reset (ST_INIT runs once normally)
- [x] 3.2 Mental trace: toggle disabled mid-animation → re-enable → state machine cleanly restarts
- [x] 3.3 Run `npm run build`
- [x] 3.4 Run `npm test`
- [x] 3.5 Run `pio run -e esp32dev_ABC_v41`