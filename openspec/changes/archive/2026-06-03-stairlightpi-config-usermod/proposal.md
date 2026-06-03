## Why

The StairLightPi usermod has two hardcoded values (fade duration = 300ms for all fades) and the `enabled` flag is not persisted in config — it only exists in runtime JSON state. Users cannot adjust fade speeds for their staircase without editing source code, and the enabled state resets on reboot.

## What Changes

- Add `_fadeUpTime` (ms) and `_fadeDownTime` (ms) as configurable parameters, replacing the hardcoded `fadeDuration = 300` in `processFades()`
- Add `enabled` (bool) to `addToConfig()` / `readFromConfig()` so it persists in cfg.json and appears as a checkbox in the Usermod Config section
- All three fields auto-render via the standard Usermod Config field generator (booleans → checkboxes, numbers → number inputs), following the same pattern as audioreactive's `enabled` and numeric config fields

## Capabilities

### New Capabilities
- `stairlightpi-config-usermod`: All configuration improvements to the StairLightPi usermod — configurable fade-up/fade-down timing and persistent enabled checkbox in Usermod Config

### Modified Capabilities
*(none — no existing specs are changed)*

## Impact

- New member variables: `_fadeUpTime` (uint16_t, default 300) and `_fadeDownTime` (uint16_t, default 300) in `usermod_StairLightPi.h`
- `processFades()` in `usermod_StairLightPi.h` uses `_fadeUpTime` when brightness increases and `_fadeDownTime` when brightness decreases, instead of hardcoded `300`
- `addToConfig()`/`readFromConfig()` gains `FadeUpTime`, `FadeDownTime`, and `enabled` entries
- Config JSON keys: `StairLightPi.FadeUpTime`, `StairLightPi.FadeDownTime`, `StairLightPi.enabled`
- All fields backward-compatible (defaults match current behavior: 300ms, enabled=true)
