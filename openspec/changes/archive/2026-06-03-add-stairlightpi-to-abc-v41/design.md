## Context

The `[env:esp32dev_ABC_v41]` build environment already exists in `platformio_override.ini` (extends `esp32dev` with 80MHz flash, debug mode, fast upload). The `stairlight_pi` usermod is already implemented at `usermods/stairlight_pi/` with a valid `library.json` and registered usermod ID (`USERMOD_ID_STAIRLIGHT_PI = 59`). The only missing link is the `custom_usermods` directive in the environment.

## Goals / Non-Goals

**Goals:**
- Activate the StairLightPi usermod when building with `pio run -e esp32dev_ABC_v41`

**Non-Goals:**
- No changes to the usermod itself, `const.h`, or any source files
- No changes to other build environments
- No changes to the `platformio.ini` (only `platformio_override.ini`)

## Decisions

- **Use `custom_usermods = stairlight_pi` (no inheritance)**: The parent `esp32dev` environment does not define `custom_usermods` by default in WLED's `platformio.ini`. Adding `stairlight_pi` directly is sufficient and avoids unnecessary complexity with `${env:esp32dev.custom_usermods}` variable expansion.
- **Single usermod only**: This environment is purpose-built for the StairLightPi project. Other usermods can be appended later if needed using the standard `custom_usermods = ${env:esp32dev_ABC_v41.custom_usermods} <other>` pattern.

## Risks / Trade-offs

- [Risk] Conflicting usermod IDs: If another usermod also uses ID 59, the build fails. → Mitigation: Already resolved — the usermod has a header guard (`#ifndef USERMOD_ID_STAIRLIGHT_PI`) with a default value of 59.
- [Risk] Build failure if `stairlight_pi` directory is missing: Unlikely in practice, as the usermod is committed in the repo.
