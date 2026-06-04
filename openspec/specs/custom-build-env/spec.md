# Custom Build Environment

## Purpose

Define a specialized PlatformIO build environment (`esp32dev_ABC_v41`) for ESP32 development with optimized flash speed and debug mode.

## Requirements

### Requirement: Custom build environment
The system SHALL provide a PlatformIO build environment `esp32dev_ABC_v41` that enables maximum flash speed and debug mode for ESP32 development.

#### Scenario: Build with custom environment succeeds
- **WHEN** user runs `pio run -e esp32dev_ABC_v41`
- **THEN** the firmware compiles successfully with:
  - `board_build.f_flash` set to `80000000L`
  - `-D WLED_DEBUG` defined in build flags
  - `upload_speed` set to `921600`

#### Scenario: Standard environment unaffected
- **WHEN** user runs `pio run -e esp32dev`
- **THEN** the build uses the original configuration without flash speed or debug overrides

### Requirement: Audioreactive usermod included
The `[env:esp32dev_ABC_v41]` environment SHALL include both the `stairlight_pi` and `audioreactive` usermods in its build.

#### Scenario: Build includes both usermods
- **WHEN** user runs `pio run -e esp32dev_ABC_v41`
- **THEN** the firmware compiles with both `stairlight_pi` and `audioreactive` usermods registered and functional

#### Scenario: Usermod ID collision avoided
- **WHEN** building with `pio run -e esp32dev_ABC_v41`
- **THEN** the `USERMOD_ID_STAIRLIGHT_PI` (59) and `USERMOD_ID_AUDIOREACTIVE` (32) definitions shall not conflict with each other or any other usermod ID in `const.h`

#### Scenario: arduinoFFT dependency resolved
- **WHEN** building with `pio run -e esp32dev_ABC_v41`
- **THEN** PlatformIO automatically resolves and links the `kosme/arduinoFFT@2.0.1` library dependency declared in `usermods/audioreactive/library.json`
