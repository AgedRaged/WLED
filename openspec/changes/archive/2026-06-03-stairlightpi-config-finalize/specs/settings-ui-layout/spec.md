## MODIFIED Requirements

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
