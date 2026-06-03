## Why

`UpwardsInterruptEnable` and `DownwardsInterruptEnable` currently gate trigger detection in `updateTriggers()`, meaning disabling them kills all animation entirely — the trigger never fires. Instead, trigger pins should support "-1 (unused)" to disable a specific trigger, and the interrupt enable flags should control whether an active animation is extended (reset `ReversePauseTimeMS`) when a trigger fires during the all-lit phase. This delivers sensible "motion-sensor keeps lights on" behavior.

## What Changes

- **BREAKING**: Pin dropdowns in `appendConfigData()` now include `-1 (unused)` as the first option, and already-occupied pins are disabled (leveraging WLED's built-in pin manager)
- **BREAKING**: Remove `_upwardsInterruptEnable` and `_downwardsInterruptEnable` guards from `updateTriggers()` — triggers always fire when the corresponding pin is configured (>= 0)
- **BREAKING**: Remove direction-reversal behavior on interrupt; instead, when a trigger fires during the all-lit phase and the corresponding interrupt enable is true, reset `_allLitTime = now` to extend the lit period
- **BREAKING**: After `_interruptCount >= _maxInterruptSeries`, transition to `ST_IDLE` instead of `ST_TRANSITION`
- Guard `pinMode()` and `digitalRead()` in `setup()` and `updateTriggers()` against pin values of `-1` (unused)
- Update README.md to reflect new semantics

## Capabilities

### New Capabilities
- `trigger-pin-unused`: Support `-1` (unused) for trigger pins with improved pin dropdowns
- `animation-extension-on-interrupt`: Interrupt enable flags extend the all-lit phase instead of reversing direction

### Modified Capabilities

None.

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h`: Changes to `updateTriggers()`, `setup()`, `processStateMachine()` (both `ST_UPWARDS` and `ST_DOWNWARDS`), `appendConfigData()`, and member defaults
- `usermods/StairLightPi/README.md`: Updated descriptions for interrupt enable fields
- **Breaking**: Direction reversal on interrupt is removed; interrupts now extend the all-lit timer
