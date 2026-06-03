## Why

The StairLightPi pin fields (`TopTriggerPin`, `BottomTriggerPin`, `LdrPin`) use capital "P" in their config key names. The Usermod Setup page in `settings_um.htm` auto-detects pin fields via `i.name.includes("pin")` (lowercase) and `f.substr(-3)==="pin"` (lowercase) to convert them to GPIO dropdowns. The capital "P" prevents this detection, so the fields remain plain `<input type="number">` boxes instead of the GPIO dropdowns used by AudioReactive and other usermods.

## What Changes

**BREAKING**: Rename config JSON keys to lowercase "pin" suffix:
- `TopTriggerPin` → `TopTriggerpin`
- `BottomTriggerPin` → `BottomTriggerpin`
- `LdrPin` → `Ldrpin`

Remove broken `makePinSelect()` calls from `appendConfigData()` (they used wrong field name format `Trigger_TopTriggerPin` instead of `StairLightPi:Trigger:TopTriggerpin`). After the key rename, the auto-detection in `settings_um.htm` will handle the conversion.

## Capabilities

### New Capabilities
- `pin-field-lowercase`: Rename StairLightPi config keys to lowercase "pin" suffix so the Usermod Setup page auto-detects them as GPIO pin fields and renders them as dropdowns with occupancy checking.

### Modified Capabilities
*(none)*

## Impact

- **Files**: `usermods/StairLightPi/usermod_StairLightPi.h` (config keys in `addToConfig`/`readFromConfig`, `appendConfigData`), `usermods/StairLightPi/README.md`
- **BREAKING**: Existing saved configs with old keys `TopTriggerPin`, `BottomTriggerPin`, `LdrPin` will silently lose these settings. Safe defaults (22, 23, 34) will apply until user reconfigures.
