# StairLight Pi UI Enhancements

## Purpose

Define UI enhancements for the StairLightPi usermod including naming conventions, pin dropdowns, Info tab toggle, and README documentation.

## Requirements

### Requirement: Rename usermod artifacts to StairLightPi

All file, class, and directory names SHALL use `StairLightPi` casing (no underscore) instead of `stairlight_pi` / `StairlightPi`.

#### Scenario: Directory renamed
- **WHEN** usermod is built
- **THEN** the source files reside in `usermods/StairLightPi/` directory

#### Scenario: Files renamed
- **WHEN** the usermod directory is inspected
- **THEN** the header file is named `usermod_StairLightPi.h` and the source file is named `usermod_StairLightPi.cpp`

#### Scenario: Class renamed
- **WHEN** the header file is compiled
- **THEN** the class is named `UsermodStairLightPi`

#### Scenario: All references updated
- **WHEN** the codebase is searched for `stairlight_pi` or `stairlight_pi_usermod`
- **THEN** all references use the new naming convention (directory path, include path, `REGISTER_USERMOD` identifier)

#### Scenario: const.h comment updated
- **WHEN** `wled00/const.h` is inspected
- **THEN** the `USERMOD_ID_STAIRLIGHT_PI` comment references the new file name `usermod_StairLightPi.h`

### Requirement: Pin selection via dropdown

GPIO pin configuration fields SHALL be rendered as dropdown selects instead of raw number inputs.

#### Scenario: TopTriggerPin is a dropdown
- **WHEN** the usermod config page is loaded
- **THEN** `TopTriggerPin` is rendered as a dropdown with valid GPIO pin options

#### Scenario: BottomTriggerPin is a dropdown
- **WHEN** the usermod config page is loaded
- **THEN** `BottomTriggerPin` is rendered as a dropdown with valid GPIO pin options

#### Scenario: LdrPin is a dropdown
- **WHEN** the usermod config page is loaded
- **THEN** `LdrPin` is rendered as a dropdown with valid GPIO pin options

#### Scenario: Platform-specific pin lists
- **WHEN** the firmware is compiled for ESP32
- **THEN** the dropdown shows ESP32-valid GPIO pins (e.g., 0-39 excluding flash/internal pins)
- **WHEN** the firmware is compiled for ESP8266
- **THEN** the dropdown shows ESP8266-valid GPIO pins (e.g., 0-16 excluding reserved pins)

#### Scenario: Backward-compatible JSON keys
- **WHEN** an existing cfg.json with `TopTriggerPin`, `BottomTriggerPin`, `LdrPin` is loaded
- **THEN** the values are read correctly (JSON key names unchanged)

### Requirement: Info tab enable/disable toggle

The usermod SHALL provide an on/off toggle button in the WLED Info tab.

#### Scenario: Toggle button visible in Info tab
- **WHEN** the Info tab is opened
- **THEN** a button with power icon and current enabled state is displayed under the usermod's info row

#### Scenario: Toggle from on to off
- **WHEN** the usermod is enabled and the toggle button is clicked
- **THEN** the usermod's `_enabled` flag is set to `false` and the button shows the off state

#### Scenario: Toggle from off to on
- **WHEN** the usermod is disabled and the toggle button is clicked
- **THEN** the usermod's `_enabled` flag is set to `true` and the button shows the on state

#### Scenario: Disabled usermod skips loop
- **WHEN** the usermod is disabled
- **THEN** `loop()` returns early without running the state machine or updating LEDs

#### Scenario: JSON state exposes enabled flag
- **WHEN** `/json/state` is requested
- **THEN** the response includes `{"StairLightPi":{"enabled":true|false}}`

#### Scenario: readFromJsonState accepts toggle
- **WHEN** `{"StairLightPi":{"enabled":false}}` is POSTed to `/json/state`
- **THEN** the usermod's `_enabled` flag is set accordingly

### Requirement: README documentation

The usermod SHALL include a `README.md` describing all configuration parameters.

#### Scenario: README exists
- **WHEN** `usermods/StairLightPi/README.md` is read
- **THEN** it documents every configuration parameter with key name, type, default value, valid range, and description

#### Scenario: Parameters grouped by category
- **WHEN** the README is inspected
- **THEN** parameters are grouped into categories: Trigger Inputs, LDR Sensor, Timing, Brightness Levels

#### Scenario: Valid ranges documented
- **WHEN** the README is inspected for a given parameter
- **THEN** the valid range or allowed values are explicitly listed
