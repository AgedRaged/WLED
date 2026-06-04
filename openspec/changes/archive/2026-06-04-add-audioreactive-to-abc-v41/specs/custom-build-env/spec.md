## MODIFIED Requirements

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
