## Context

WLED's build system uses PlatformIO. The `platformio.ini` defines many environments, including `esp32dev` (standard) and `esp32dev_debug` (debug mode only). However, no environment combines maximum flash speed (80MHz) with debug mode. PlatformIO supports `platformio_override.ini` for user-specific overrides without modifying the main config.

## Goals / Non-Goals

**Goals:**
- Provide a `platformio_override.ini` with a single custom environment `[env:esp32dev_ABC_v41]`
- Environment extends `esp32dev` with `board_build.f_flash = 80000000L` and debug flags

**Non-Goals:**
- Not modifying `platformio.ini` or any existing environment
- Not adding any new source code or feature flags
- Not changing the default build target

## Decisions

- **Extend `esp32dev` over `esp32`**: Using `extends = env:esp32dev` inherits the board, partition scheme, and all flags from the standard ESP32 dev environment. This avoids duplicating common settings.
- **80MHz flash speed**: `board_build.f_flash = 80000000L` is the maximum safe speed for ESP32 with QIO/DIO flash modes.
- **Debug via `-D WLED_DEBUG`**: Matches the pattern used by the existing `esp32dev_debug` environment (line 467 of `platformio.ini`). Keeps debug output concise without enabling verbose ESP8266-style debugging.
- **`upload_speed = 921600`**: Standard fast upload speed used by other environments.

## Risks / Trade-offs

- [Risk] Flash corruption: Running at 80MHz requires stable hardware. Some boards may not be rated for this speed. → Mitigation: Document that users should verify their specific ESP32 module supports 80MHz.
- [Risk] Build name collision: The environment name `esp32dev_ABC_v41` could conflict with upstream additions. → Mitigation: Using a project-specific suffix (`ABC_v41`) avoids collisions.
