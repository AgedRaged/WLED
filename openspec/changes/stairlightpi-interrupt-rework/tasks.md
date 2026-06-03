## 1. Support pin -1 (unused) in trigger handling

- [ ] 1.1 Guard `pinMode()` in `setup()` — skip `pinMode(_topTriggerPin, ...)` if `_topTriggerPin < 0`, same for `_bottomTriggerPin`
- [ ] 1.2 Guard `digitalRead()` in `updateTriggers()` — skip top trigger read if `_topTriggerPin < 0`, skip bottom trigger read if `_bottomTriggerPin < 0`

## 2. Remove interrupt enable guards from trigger detection

- [ ] 2.1 Remove `if (_upwardsInterruptEnable)` guard around `_topTriggerFired = true` in `updateTriggers()`
- [ ] 2.2 Remove `if (_downwardsInterruptEnable)` guard around `_bottomTriggerFired = true` in `updateTriggers()`

## 3. Rewrite state machine for extension semantics

- [ ] 3.1 In `ST_UPWARDS` step-by-step section: replace reversal logic with simple trigger clear (no direction change), but still count `_interruptCount` and transition to `ST_IDLE` when `_maxInterruptSeries` reached
- [ ] 3.2 In `ST_UPWARDS` all-lit section: replace reversal logic with extension — if trigger fires and its interrupt enable is true, reset `_allLitTime = now` and increment `_interruptCount`; if `_interruptCount >= _maxInterruptSeries`, go to `ST_IDLE`; if trigger fires but interrupt enable is false, clear it silently
- [ ] 3.3 In `ST_DOWNWARDS` step-by-step section: same changes as 3.1
- [ ] 3.4 In `ST_DOWNWARDS` all-lit section: same changes as 3.2
- [ ] 3.5 Ensure `_interruptCount` is reset to 0 on fresh entry to `ST_UPWARDS`/`ST_DOWNWARDS` from `ST_DARK`

## 4. Update pin dropdowns with -1 and pin occupancy

- [ ] 4.1 Add `-1` as the first pin option with label `"unused"` in `appendConfigData()`

## 5. Update README

- [ ] 5.1 Update `UpwardsInterruptEnable` description to explain extension (reset ReversePauseTimeMS) instead of reversal
- [ ] 5.2 Update `DownwardsInterruptEnable` description similarly
- [ ] 5.3 Document that pin `-1` disables the trigger

## 6. Build and verify

- [ ] 6.1 Run `npm run build`
- [ ] 6.2 Run `npm test`
- [ ] 6.3 Run `pio run -e esp32dev_ABC_v41`
