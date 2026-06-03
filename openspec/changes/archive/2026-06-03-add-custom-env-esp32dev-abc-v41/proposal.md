## Why

The existing `platformio.ini` has no pre-configured environment that simultaneously enables maximum flash speed (80MHz) and debug mode for the ESP32 dev board. Developers who need both must manually edit `platformio_override.ini` each time. A dedicated environment reduces friction and ensures consistent, reproducible builds.

## What Changes

- Create a `platformio_override.ini` with a custom `[env:esp32dev_ABC_v41]` environment that:
  - Extends the standard `esp32dev` environment
  - Sets `board_build.f_flash = 80000000L` for maximum flash speed
  - Includes `-D WLED_DEBUG` to enable debug output
  - Uses `upload_speed = 921600` for fast flashing

## Capabilities

### New Capabilities
- `custom-build-env`: A reusable custom PlatformIO build environment with maximum flash speed and debug mode enabled

### Modified Capabilities
- *(none — no existing spec-level behavior is changed)*

## Impact

- New file `platformio_override.ini` at project root
- No changes to existing environments, source code, or dependencies
- Users build with `pio run -e esp32dev_ABC_v41` instead of the default `esp32dev`
