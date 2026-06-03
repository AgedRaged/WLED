# Rename Interrupt Flags

## Purpose

Define the renaming of interrupt enable flags from ambiguous UpwardsInterruptEnable/DownwardsInterruptEnable to descriptive ExtendReversePauseTimeOnTopTrigger/ExtendReversePauseTimeOnBtmTrigger, along with config UI reorder and legacy key handling.

## Requirements

### Requirement: Config UI reorder
The config UI SHALL display `ExtendReversePauseTimeOnTopTrigger` and `ExtendReversePauseTimeOnBtmTrigger` immediately after `BottomDebounceMs`, before the LDR Sensor section.

#### Scenario: Field order in config page
- **WHEN** the user opens the StairLightPi config page
- **THEN** the trigger section shows fields in this order: TopTriggerPin, TopTriggerActiveLevel, TopDebounceMs, BottomTriggerPin, BottomTriggerActiveLevel, BottomDebounceMs, ExtendReversePauseTimeOnTopTrigger, ExtendReversePauseTimeOnBtmTrigger

### Requirement: Old config keys ignored
Saved JSON config containing `UpwardsInterruptEnable` or `DownwardsInterruptEnable` SHALL be silently ignored; the new keys `ExtendReversePauseTimeOnTopTrigger` and `ExtendReversePauseTimeOnBtmTrigger` SHALL default to `true` when absent.

#### Scenario: Loading legacy config
- **WHEN** a saved config contains `{"StairLightPi":{"Trigger":{"UpwardsInterruptEnable":false}}}`
- **THEN** the usermod loads with `_extendReversePauseTimeOnTopTrigger = true` (default)

### Requirement: Rename UpwardsInterruptEnable to ExtendReversePauseTimeOnTopTrigger
- **FROM**: `_upwardsInterruptEnable` / config key `UpwardsInterruptEnable`
- **TO**: `_extendReversePauseTimeOnTopTrigger` / config key `ExtendReversePauseTimeOnTopTrigger`

#### Scenario: Member variable renamed
- **WHEN** the usermod reads its config
- **THEN** the member variable `_extendReversePauseTimeOnTopTrigger` SHALL be set from `ExtendReversePauseTimeOnTopTrigger` in JSON config

#### Scenario: Config JSON uses new key
- **WHEN** `addToConfig` is called
- **THEN** the JSON output SHALL contain key `ExtendReversePauseTimeOnTopTrigger` (not `UpwardsInterruptEnable`)

### Requirement: Rename DownwardsInterruptEnable to ExtendReversePauseTimeOnBtmTrigger
- **FROM**: `_downwardsInterruptEnable` / config key `DownwardsInterruptEnable`
- **TO**: `_extendReversePauseTimeOnBtmTrigger` / config key `ExtendReversePauseTimeOnBtmTrigger`

#### Scenario: Member variable renamed
- **WHEN** the usermod reads its config
- **THEN** the member variable `_extendReversePauseTimeOnBtmTrigger` SHALL be set from `ExtendReversePauseTimeOnBtmTrigger` in JSON config

#### Scenario: Config JSON uses new key
- **WHEN** `addToConfig` is called
- **THEN** the JSON output SHALL contain key `ExtendReversePauseTimeOnBtmTrigger` (not `DownwardsInterruptEnable`)

### Requirement: State machine references updated
All 8 references in `processStateMachine()` SHALL use the new variable names.

#### Scenario: ST_UPWARDS all-lit uses new name
- **WHEN** in ST_UPWARDS all-lit phase
- **THEN** `_extendReversePauseTimeOnBtmTrigger` SHALL be checked for bottom trigger extension

#### Scenario: ST_DOWNWARDS all-lit uses new name
- **WHEN** in ST_DOWNWARDS all-lit phase
- **THEN** `_extendReversePauseTimeOnTopTrigger` SHALL be checked for top trigger extension
