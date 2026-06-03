## Why

The `[env:esp32dev_ABC_v41]` build environment already includes the `stairlight_pi` usermod but not the `audioreactive` usermod. Adding audioreactive enables sound-reactive lighting effects on this custom environment without requiring a separate build or manual edits after every pull.

## What Changes

- Add `audioreactive` to `custom_usermods` in the `[env:esp32dev_ABC_v41]` section of `platformio_override.ini`
- No other files or configurations are modified

## Capabilities

### New Capabilities
- *(none — both the custom build environment and the audioreactive usermod already exist; this change only activates the usermod in the existing environment)*

### Modified Capabilities
- `custom-build-env`: Add `audioreactive` usermod inclusion to the environment requirements

## Impact

- Single-line change to `platformio_override.ini`
- No changes to usermod source files, `const.h`, or other build environments
- No new dependencies introduced (audioreactive's `arduinoFFT` dependency is already declared in its `library.json`)
- Users building with `pio run -e esp32dev_ABC_v41` automatically get both `stairlight_pi` and `audioreactive` usermods
