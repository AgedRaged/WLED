## Why

The config parameters `UpwardsInterruptEnable` and `DownwardsInterruptEnable` are misleadingly named — they no longer control direction reversal or interrupt gating. They only control whether a trigger extends the all-lit pause timer. The current names suggest direction-based behavior that no longer exists.

## What Changes

- Rename `_upwardsInterruptEnable` → `_extendReversePauseTimeOnTopTrigger` and the config key `UpwardsInterruptEnable` → `ExtendReversePauseTimeOnTopTrigger`
- Rename `_downwardsInterruptEnable` → `_extendReversePauseTimeOnBtmTrigger` and the config key `DownwardsInterruptEnable` → `ExtendReversePauseTimeOnBtmTrigger`
- Reorder these two fields in the config UI (and config JSON) to appear after `BottomDebounceMs` instead of at the end of the trigger section
- No behavioral changes — rename only

## Capabilities

### New Capabilities
- `rename-interrupt-flags`: Rename and reorder the two interrupt enable config parameters in the StairLightPi usermod to reflect their actual behavior (all-lit timer extension), and reposition them in the config UI order.

### Modified Capabilities
*(none — no existing specs to modify)*

## Impact

- **Files**: `usermods/StairLightPi/usermod_StairLightPi.h` (member vars, `addToConfig`, `readFromConfig`, `appendConfigData`, `processStateMachine`), `usermods/StairLightPi/README.md`
- **Behavior**: None — purely cosmetic rename and UI reorder
- **Config migration**: Existing saved configs with old key names will silently lose these settings (will fall back to defaults `true`)
