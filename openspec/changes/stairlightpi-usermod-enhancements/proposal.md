## Why

The existing StairLightPi usermod (`usermods/stairlight_pi/`) works but has several UX and code quality shortcomings: pin numbers are entered as raw integers (error-prone), the usermod cannot be toggled on/off from the Info tab (requires a reboot or config reload), the directory/file naming uses underscores inconsistently with the `StairLightPi` display name, and there is no documentation for end-users.

## What Changes

- Rename usermod directory from `stairlight_pi/` to `StairLightPi/`, files from `usermod_stairlight_pi.*` to `usermod_StairLightPi.*`, class from `UsermodStairlightPi` to `UsermodStairLightPi`, and update all references throughout the codebase (`const.h`, `platformio_override.usermods.ini`, etc.)
- Add `appendConfigData()` to render GPIO pin fields as dropdowns (using `makePinSelect` / `addDropdown` + `addOption` pattern from audioreactive) for `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin`
- Add on/off toggle button on the Info tab via `addToJsonInfo()` and `readFromJsonState()`, following the pattern from `multi_relay` and `PIR_sensor_switch` usermods
- Create `usermods/StairLightPi/README.md` documenting all configuration parameters with their valid ranges, default values, and descriptions

## Capabilities

### New Capabilities
- `stairlight-pi-ui-enhancements`: All UI/UX improvements to the existing StairLightPi usermod — pin dropdown configuration, Info tab enable/disable toggle, and user-facing README documentation

### Modified Capabilities
*(none — no existing specs are changed)*

## Impact

- Directory rename: `usermods/stairlight_pi/` → `usermods/StairLightPi/`
- File rename: `usermod_stairlight_pi.h` → `usermod_StairLightPi.h`, `usermod_stairlight_pi.cpp` → `usermod_StairLightPi.cpp`
- Class rename: `UsermodStairlightPi` → `UsermodStairLightPi`
- Update all references in `wled00/const.h`, `usermods/platformio_override.usermods.ini`, any `openspec/` specs referencing old paths
- New file: `usermods/StairLightPi/README.md`
- Pin config fields change from number `input` to `select` dropdowns (backward-compatible JSON config keys unchanged)
