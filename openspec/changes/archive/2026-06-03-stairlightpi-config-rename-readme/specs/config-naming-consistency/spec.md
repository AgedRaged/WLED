## ADDED Requirements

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
