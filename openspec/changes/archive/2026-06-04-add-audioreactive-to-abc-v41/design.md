## Context

The `[env:esp32dev_ABC_v41]` build environment in `platformio_override.ini` currently includes `custom_usermods = stairlight_pi`. The `audioreactive` usermod exists at `usermods/audioreactive/` with a valid `library.json`, a registered usermod ID (`USERMOD_ID_AUDIOREACTIVE = 32` in `const.h:193`), and a dependency on `arduinoFFT` (declared in its `library.json`, automatically resolved by PlatformIO). The usermod is already activated in several other build environments in `platformio.ini`. The only missing link is adding it to the ABC v41 environment.

## Goals / Non-Goals

**Goals:**
- Activate the `audioreactive` usermod when building with `pio run -e esp32dev_ABC_v41`

**Non-Goals:**
- No changes to the usermod itself, `const.h`, or any source files
- No changes to other build environments
- No changes to the `platformio.ini` (only `platformio_override.ini`)
- No removal of the existing `stairlight_pi` usermod — both will coexist

## Decisions

- **Use `custom_usermods = stairlight_pi audioreactive` (space-separated list)**: PlatformIO's `custom_usermods` directive accepts space-separated usermod directory names. Both usermods will be included.
- **Keep both usermods**: The environment was purpose-built for the StairLightPi project; audioreactive is additive without conflict. Usermod IDs 59 and 32 are distinct and do not collide.

## Risks / Trade-offs

- [Risk] `arduinoFFT` dependency resolution fails if the library is not available in PlatformIO registry. → Mitigation: The library is widely available (`kosme/arduinoFFT@2.0.1`) and already used by other `audioreactive` environments in `platformio.ini`. No new risk.
- [Risk] Combined flash usage of both usermods could exceed available space on certain board configurations. → Mitigation: The `esp32dev` target has ample flash; this is a non-issue for the ABC v41 environment.
- [Risk] Build failure if `audioreactive` directory is missing. → Mitigation: The usermod is committed in the repo at `usermods/audioreactive/`.
