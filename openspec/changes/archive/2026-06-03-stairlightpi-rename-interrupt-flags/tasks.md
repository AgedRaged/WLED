## 1. Rename member variables in usermod_StairLightPi.h

- [x] 1.1 Rename `_upwardsInterruptEnable` → `_extendReversePauseTimeOnTopTrigger` in the member declaration (line 18)
- [x] 1.2 Rename `_downwardsInterruptEnable` → `_extendReversePauseTimeOnBtmTrigger` in the member declaration (line 19)
- [x] 1.3 Update all 4 references in ST_UPWARDS all-lit section of `processStateMachine()` (~lines 370-380)
- [x] 1.4 Update all 4 references in ST_DOWNWARDS all-lit section of `processStateMachine()` (~lines 436-460)
- [x] 2.1 Rename keys in `addToConfig()` — `UpwardsInterruptEnable` → `ExtendReversePauseTimeOnTopTrigger`, `DownwardsInterruptEnable` → `ExtendReversePauseTimeOnBtmTrigger`
- [x] 2.2 Reorder the two fields in `addToConfig()` to appear immediately after `BottomDebounceMs` (already in correct position)
- [x] 2.3 Rename keys in `readFromConfig()` — update `getJsonValue` calls to new key names
- [x] 2.4 Reorder the two `getJsonValue` calls in `readFromConfig()` to match `addToConfig()` order (already in correct position)
- [x] 3.1 Reorder the two booleans in the UI field array so they appear after `BottomDebounceMs` (already in correct position)
- [x] 4.1 Update README.md Trigger Inputs table: rename parameters and update descriptions
- [x] 4.2 Reorder the two rows in the table to appear after `BottomDebounceMs` (already in correct position)