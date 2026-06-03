# Settings UI Layout

## Purpose

Define the layout and organization of StairLightPi configuration fields in the Usermod Setup page, including logical grouping with dividers, pin dropdown helpers, and active level dropdown controls.

## Requirements

### Requirement: Enabled checkbox at top of settings
The StairLightPi usermod settings SHALL display the `enabled` checkbox as the first field in the Usermod Setup page, before all other configuration fields. A horizontal divider rule (`<hr>`) SHALL immediately follow the enabled field to visually separate it from the grouped configuration below.

#### Scenario: Enabled checkbox renders first
- **WHEN** the Usermod Setup page is loaded and the StairLightPi config section is rendered
- **THEN** the `enabled` checkbox SHALL be the first input field in the StairLightPi section, followed by an `<hr>` element

### Requirement: Logical grouping of configuration fields with dividers
The remaining configuration fields SHALL be organized into the following groups, each separated by a horizontal divider rule:

- **Trigger**: TopTriggerpin, BottomTriggerpin, TopTriggerActiveLevel, BottomTriggerActiveLevel, TopTriggerDebounceMs, BottomTriggerDebounceMs, ExtendReversePauseTimeOnTopTrigger, ExtendReversePauseTimeOnBtmTrigger
- **LDR Sensor**: Ldrpin, LightLevelThreshold, LightLevelHystUp, LightLevelHystDn, LightLevelStableBufLen, LightLevelReadoutsPerSecond, LDRinvert
- **Timing**: PauseBetweenStepsMs, ReversePauseTimeMS, MaxInterruptSeries, FadeUpTimeMs, FadeDownTimeMs, FadeAmbientOnOffTimeMs
- **Brightness**: AmbientLightLevel, FullOnLevel, LightOffLevel

Each group SHALL have a group title and an `<hr class="sml">` before it, generated automatically via nested JSON objects in `addToConfig()`.

#### Scenario: Groups render with updated field names
- **WHEN** the StairLightPi settings section is rendered
- **THEN** the fields SHALL appear with their new names (TopTriggerDebounceMs, PauseBetweenStepsMs, FadeAmbientOnOffTimeMs, etc.)
- **AND** the LDR Sensor group SHALL include the LDRinvert field
- **AND** the ExtendReversePauseTime fields SHALL appear in the Trigger group (not UpwardsInterruptEnable/DownwardsInterruptEnable)

### Requirement: TopTriggerActiveLevel and BottomTriggerActiveLevel use dropdown
The fields `TopTriggerActiveLevel` and `BottomTriggerActiveLevel` SHALL be rendered as dropdown selects (via `addDropdown()`) with options `0` (label `LOW`) and `1` (label `HIGH`) instead of a free number input field.

#### Scenario: Active level dropdown renders
- **WHEN** the Trigger configuration section is rendered
- **THEN** `TopTriggerActiveLevel` and `BottomTriggerActiveLevel` SHALL be displayed as dropdown elements with options "LOW" (value 0) and "HIGH" (value 1)
- **AND** the user SHALL NOT be able to enter free-form values

### Requirement: Pin dropdown helpers match new group names
The `appendConfigData()` method SHALL emit `addDropdown()` calls with the full group-prefixed field names (e.g., `Trigger:TopTriggerPin`) so that the pin-to-dropdown conversion in `settings_um.htm` correctly identifies the nested input elements.

#### Scenario: Pin dropdowns populate correctly
- **WHEN** the settings page loads and `appendConfigData()` runs
- **THEN** the `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin` inputs SHALL be replaced with dropdown selectors containing the available GPIO pins
