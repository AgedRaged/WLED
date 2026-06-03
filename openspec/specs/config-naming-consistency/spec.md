# Config Naming Consistency

## Purpose

Define consistent naming conventions for configuration keys and internal variables, specifically renaming parameters to include `Ms` suffix for clarity and standardizing field names across the config interface.

## Requirements

### Requirement: FadeUpTime renamed to FadeUpTimeMs
The JSON config key `FadeUpTime` SHALL be renamed to `FadeUpTimeMs`. The corresponding C++ member variable SHALL be renamed from `_fadeUpTime` to `_fadeUpTimeMs`. All internal references SHALL use the new name.

#### Scenario: Config emits FadeUpTimeMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `FadeUpTimeMs` (not `FadeUpTime`)

#### Scenario: Config reads FadeUpTimeMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the fade up duration from the JSON key `FadeUpTimeMs` with a default of 300

#### Scenario: Internal variable renamed
- **WHEN** the fade logic references the fade-up duration
- **THEN** it SHALL use the member variable `_fadeUpTimeMs`

### Requirement: FadeDownTime renamed to FadeDownTimeMs
The JSON config key `FadeDownTime` SHALL be renamed to `FadeDownTimeMs`. The corresponding C++ member variable SHALL be renamed from `_fadeDownTime` to `_fadeDownTimeMs`. All internal references SHALL use the new name.

#### Scenario: Config emits FadeDownTimeMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `FadeDownTimeMs` (not `FadeDownTime`)

#### Scenario: Config reads FadeDownTimeMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the fade down duration from the JSON key `FadeDownTimeMs` with a default of 300

#### Scenario: Internal variable renamed
- **WHEN** the fade logic references the fade-down duration
- **THEN** it SHALL use the member variable `_fadeDownTimeMs`

### Requirement: FadeOffTimeMs renamed to FadeAmbientOnOffTimeMs
The JSON config key `FadeOffTimeMs` SHALL be renamed to `FadeAmbientOnOffTimeMs`. The corresponding C++ member variable SHALL be renamed from `_fadeOffTimeMs` to `_fadeAmbientOnOffTimeMs`. All internal references SHALL use the new name.

#### Scenario: Config emits FadeAmbientOnOffTimeMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `FadeAmbientOnOffTimeMs` (not `FadeOffTimeMs`)

#### Scenario: Config reads FadeAmbientOnOffTimeMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the off↔ambient fade duration from the JSON key `FadeAmbientOnOffTimeMs` with a default of 800

#### Scenario: Internal variable renamed
- **WHEN** the processFades() logic references the off↔ambient duration
- **THEN** it SHALL use the member variable `_fadeAmbientOnOffTimeMs`

### Requirement: TopDebounceMs renamed to TopTriggerDebounceMs
The JSON config key `TopDebounceMs` SHALL be renamed to `TopTriggerDebounceMs`. The corresponding C++ member variable SHALL be renamed from `_topDebounceMs` to `_topTriggerDebounceMs`. All internal references SHALL use the new name.

#### Scenario: Config emits TopTriggerDebounceMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `TopTriggerDebounceMs` (not `TopDebounceMs`)

#### Scenario: Config reads TopTriggerDebounceMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the top trigger debounce duration from the JSON key `TopTriggerDebounceMs` with a default of 50

### Requirement: BottomDebounceMs renamed to BottomTriggerDebounceMs
The JSON config key `BottomDebounceMs` SHALL be renamed to `BottomTriggerDebounceMs`. The corresponding C++ member variable SHALL be renamed from `_bottomDebounceMs` to `_bottomTriggerDebounceMs`. All internal references SHALL use the new name.

#### Scenario: Config emits BottomTriggerDebounceMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `BottomTriggerDebounceMs` (not `BottomDebounceMs`)

#### Scenario: Config reads BottomTriggerDebounceMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the bottom trigger debounce duration from the JSON key `BottomTriggerDebounceMs` with a default of 50

### Requirement: PauseBetweenTwoStepsMS renamed to PauseBetweenStepsMs
The JSON config key `PauseBetweenTwoStepsMS` SHALL be renamed to `PauseBetweenStepsMs`. The corresponding C++ member variable SHALL be renamed from `_pauseBetweenTwoStepsMS` to `_pauseBetweenStepsMs`. All internal references SHALL use the new name.

#### Scenario: Config emits PauseBetweenStepsMs
- **WHEN** `addToConfig()` is called
- **THEN** the JSON object SHALL contain the key `PauseBetweenStepsMs` (not `PauseBetweenTwoStepsMS`)

#### Scenario: Config reads PauseBetweenStepsMs
- **WHEN** `readFromConfig()` is called
- **THEN** it SHALL read the step-to-step pause duration from the JSON key `PauseBetweenStepsMs` with a default of 0
