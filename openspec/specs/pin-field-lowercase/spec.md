# Pin Field Lowercase

## Purpose

Define the convention that JSON config keys for pin fields use lowercase "pin" suffix to match auto-detection in `settings_um.htm`.

## Requirements

### Requirement: Config keys use lowercase "pin" suffix
The JSON config keys for pin fields SHALL use lowercase "pin" to match the auto-detection in `settings_um.htm`.

#### Scenario: TopTriggerpin in config
- **WHEN** `addToConfig()` is called
- **THEN** the JSON output SHALL contain key `TopTriggerpin` (not `TopTriggerPin`)

#### Scenario: BottomTriggerpin in config
- **WHEN** `addToConfig()` is called
- **THEN** the JSON output SHALL contain key `BottomTriggerpin` (not `BottomTriggerPin`)

#### Scenario: Ldrpin in config
- **WHEN** `addToConfig()` is called
- **THEN** the JSON output SHALL contain key `Ldrpin` (not `LdrPin`)

#### Scenario: Pin fields render as dropdowns
- **WHEN** the Usermod Setup page loads
- **THEN** `TopTriggerpin` SHALL be rendered as a `<select>` GPIO dropdown with occupancy checking
- **AND** `BottomTriggerpin` SHALL be rendered as a `<select>` GPIO dropdown
- **AND** `Ldrpin` SHALL be rendered as a `<select>` GPIO dropdown

### Requirement: makePinSelect calls removed
The `appendConfigData()` method SHALL NOT emit `makePinSelect()` calls, as the auto-detection handles conversion.

#### Scenario: No makePinSelect in output
- **WHEN** `appendConfigData()` is called
- **THEN** the output SHALL NOT contain `makePinSelect`
