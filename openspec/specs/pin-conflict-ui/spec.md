# Pin Conflict UI

## Purpose

Define the pin selection UI behavior for StairLightPi using WLED's makePinSelect for conflict detection and occupied pin display.

## Requirements

### Requirement: Pin dropdowns use makePinSelect
The StairLightPi config UI SHALL use WLED's `makePinSelect()` for `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin` instead of manual `addDropdown()`/`addOption()` calls.

#### Scenario: TopTriggerPin uses makePinSelect
- **WHEN** the StairLightPi config page loads
- **THEN** `makePinSelect('Trigger_TopTriggerPin', 0)` SHALL be called

#### Scenario: BottomTriggerPin uses makePinSelect
- **WHEN** the StairLightPi config page loads
- **THEN** `makePinSelect('Trigger_BottomTriggerPin', 0)` SHALL be called

#### Scenario: LdrPin uses makePinSelect with ADC flag
- **WHEN** the StairLightPi config page loads
- **THEN** `makePinSelect('LDR_Sensor_LdrPin', 4)` SHALL be called (ADC filter)

### Requirement: Occupied pins disabled
Pins in use by other system components SHALL appear greyed out (disabled) in the dropdown and show the owner name.

#### Scenario: Occupied pin is disabled
- **WHEN** GPIO 12 is already in use by another usermod
- **THEN** the dropdown option for GPIO 12 SHALL have `disabled=true` and the label SHALL include the owner name

### Requirement: Manual pin list removed
The static `esp32Pins[]` and `esp8266Pins[]` arrays SHALL be removed from `appendConfigData()`.

#### Scenario: No hardcoded pin arrays
- **WHEN** `appendConfigData()` is called
- **THEN** the function SHALL NOT reference `esp32Pins` or `esp8266Pins` arrays

### Requirement: ValidateConfig simplified
The `validateConfig` function SHALL be simplified to a no-op returning `true`, as pin conflict detection is handled natively by `makePinSelect`.

#### Scenario: ValidateConfig returns true
- **WHEN** the user saves the config page
- **THEN** `validateConfig()` SHALL return `true` without alerts
