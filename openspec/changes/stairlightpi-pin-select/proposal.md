## Why

The StairLightPi config UI manually builds pin dropdowns via `addDropdown()`/`addOption()` without checking pin occupancy. Users can select pins already in use by other usermods (e.g., audioreactive), causing runtime conflicts. WLED provides `makePinSelect()` which automatically greys out occupied pins.

## What Changes

- Replace the manual `addDropdown`/`addOption` loop in `appendConfigData()` with `makePinSelect()` calls for `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin`
- Remove the pin list constants (`esp32Pins[]`, `esp8266Pins[]`)
- The existing `validateConfig` JS function can be simplified (the `-1` check is handled by `makePinSelect` natively)
- No behavioral changes to firmware logic — UI only

## Capabilities

### New Capabilities
- `pin-conflict-ui`: Replace manual pin dropdown generation in the StairLightPi config UI with WLED's `makePinSelect()` mechanism, which automatically detects and greys out pins already in use by other system components.

### Modified Capabilities
*(none)*

## Impact

- **Files**: `usermods/StairLightPi/usermod_StairLightPi.h` (`appendConfigData` method)
- **Behavior**: Users will see occupied pins greyed out with owner name in parentheses, matching the audioreactive usermod UX
- **Dependencies**: Requires `common.js` `makePinSelect()` (available in all WLED builds)
