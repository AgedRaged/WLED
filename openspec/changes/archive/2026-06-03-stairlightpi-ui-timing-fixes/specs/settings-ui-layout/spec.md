## ADDED Requirements

### Requirement: Enabled checkbox at top of settings
The StairLightPi usermod settings SHALL display the `enabled` checkbox as the first field in the Usermod Setup page, before all other configuration fields. A horizontal divider rule (`<hr>`) SHALL immediately follow the enabled field to visually separate it from the grouped configuration below.

#### Scenario: Enabled checkbox renders first
- **WHEN** the Usermod Setup page is loaded and the StairLightPi config section is rendered
- **THEN** the `enabled` checkbox SHALL be the first input field in the StairLightPi section, followed by an `<hr>` element

### Requirement: Logical grouping of configuration fields with dividers
The remaining configuration fields SHALL be organized into the following groups, each separated by a horizontal divider rule:

- **Trigger**: TopTriggerPin, BottomTriggerPin, TopTriggerActiveLevel, BottomTriggerActiveLevel, TopDebounceMs, BottomDebounceMs, UpwardsInterruptEnable, DownwardsInterruptEnable
- **LDR Sensor**: LdrPin, LightLevelThreshold, LightLevelHystUp, LightLevelHystDn, LightLevelStableBufLen, LightLevelReadoutsPerSecond
- **Timing**: PauseBetweenTwoStepsMS, ReversePauseTimeMS, MaxInterruptSeries, FadeUpTime, FadeDownTime
- **Brightness**: AmbientLightLevel, FullOnLevel, LightOffLevel

Each group SHALL have a group title and an `<hr class="sml">` before it, generated automatically via nested JSON objects in `addToConfig()`.

#### Scenario: Groups render with dividers and titles
- **WHEN** the StairLightPi settings section is rendered
- **THEN** the fields SHALL appear in the order: enabled, `<hr>`, Trigger group, `<hr>`, LDR Sensor group, `<hr>`, Timing group, `<hr>`, Brightness group
- **AND** each group SHALL display its group name as a title above its fields

### Requirement: Pin dropdown helpers match new group names
The `appendConfigData()` method SHALL emit `addDropdown()` calls with the full group-prefixed field names (e.g., `Trigger:TopTriggerPin`) so that the pin-to-dropdown conversion in `settings_um.htm` correctly identifies the nested input elements.

#### Scenario: Pin dropdowns populate correctly
- **WHEN** the settings page loads and `appendConfigData()` runs
- **THEN** the `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin` inputs SHALL be replaced with dropdown selectors containing the available GPIO pins
