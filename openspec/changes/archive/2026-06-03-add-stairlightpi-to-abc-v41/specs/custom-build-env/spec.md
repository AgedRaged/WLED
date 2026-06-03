## ADDED Requirements

### Requirement: StairLightPi usermod included
The `[env:esp32dev_ABC_v41]` environment SHALL include the `stairlight_pi` usermod in its build.

#### Scenario: Build includes StairLightPi
- **WHEN** user runs `pio run -e esp32dev_ABC_v41`
- **THEN** the firmware compiles with the StairLightPi usermod registered and functional

#### Scenario: Usermod ID collision avoided
- **WHEN** building with `pio run -e esp32dev_ABC_v41`
- **THEN** the `USERMOD_ID_STAIRLIGHT_PI` definition shall not conflict with any other usermod ID in `const.h`
