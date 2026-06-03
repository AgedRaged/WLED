# Trigger Pin Unused

## Purpose

Define the behavior when trigger pins are set to -1, disabling the corresponding trigger and providing an "unused" option in the pin dropdown.

## Requirements

### Requirement: Pin -1 disables trigger
When `TopTriggerPin` or `BottomTriggerPin` is set to `-1`, the corresponding trigger SHALL be disabled. `setup()` SHALL skip `pinMode()` for that pin. `updateTriggers()` SHALL skip `digitalRead()` and debounce logic for that pin.

#### Scenario: Pin -1 skips setup
- **WHEN** `_topTriggerPin == -1`
- **THEN** `pinMode()` SHALL NOT be called for `_topTriggerPin` during `setup()`

#### Scenario: Pin -1 skips trigger reading
- **WHEN** `_topTriggerPin == -1`
- **THEN** `updateTriggers()` SHALL NOT read or debounce the top trigger

### Requirement: Pin dropdown includes -1 as unused
The `appendConfigData()` SHALL emit `-1` as the first option in the pin dropdown with the label `"unused"`. Already-occupied pins SHALL be rendered as disabled via the WLED settings page pin manager.

#### Scenario: Unused option in dropdown
- **WHEN** the StairLightPi settings are rendered
- **THEN** the `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin` dropdowns SHALL include an option with value `-1` and label `"unused"` as the first entry
