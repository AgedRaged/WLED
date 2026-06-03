## Why

The `[env:esp32dev_ABC_v41]` build environment exists but does not include the `stairlight_pi` usermod. Users who need both the custom environment configuration (80MHz flash, debug mode) and the StairLightPi usermod must manually add it each time. Including it directly reduces friction and ensures a reproducible build.

## What Changes

- Add `custom_usermods = stairlight_pi` to the `[env:esp32dev_ABC_v41]` section in `platformio_override.ini`
- No other files or configurations are modified

## Capabilities

### New Capabilities
- *(none — StairLightPi usermod already exists; this change only activates it in an existing build environment)*

### Modified Capabilities
- `custom-build-env`: Add StairLightPi usermod inclusion to the existing custom build environment requirements

## Impact

- Single-line change to `platformio_override.ini`
- No changes to existing usermod files, source code, or other build environments
- Users building with `pio run -e esp32dev_ABC_v41` automatically get the StairLightPi usermod
