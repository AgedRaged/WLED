# PinManager Registration

## Purpose

Define the integration of StairLightPi with the WLED PinManager system for pin ownership tracking, allocation, and deallocation.

## Requirements

### Requirement: PinOwner entry for StairLightPi
The `PinOwner` enum in `pin_manager.h` SHALL include `UM_StairLightPi = USERMOD_ID_STAIRLIGHT_PI`.

#### Scenario: PinOwner has StairLightPi
- **WHEN** `PinManager::allocatePin(pin, false, PinOwner::UM_StairLightPi)` is called
- **THEN** the pin SHALL be registered as owned by StairLightPi

### Requirement: Pins allocated in setup
The `setup()` method SHALL call `PinManager::allocatePin()` for `_topTriggerPin`, `_bottomTriggerPin`, and `_ldrPin` with the `UM_StairLightPi` owner tag. If allocation fails, `pinMode()` SHALL NOT be called for that pin.

#### Scenario: Trigger pin allocated in setup
- **WHEN** `setup()` runs and `_topTriggerPin >= 0`
- **THEN** `PinManager::allocatePin(_topTriggerPin, false, PinOwner::UM_StairLightPi)` SHALL be called

#### Scenario: Allocation failure disables pin
- **WHEN** `PinManager::allocatePin` returns `false` for `_topTriggerPin`
- **THEN** `pinMode()` SHALL NOT be called for that pin

### Requirement: Pin deallocation on config change
The `readFromConfig()` method SHALL detect pin value changes and deallocate old pins via `PinManager::deallocatePin()` before allocating new ones.

#### Scenario: Trigger pin changed in config
- **WHEN** `_topTriggerPin` changes from 22 to 23 in saved config
- **THEN** the old pin 22 SHALL be deallocated and pin 23 SHALL be allocated

### Requirement: Occupied pins greyed out in UI
After pin registration, `makePinSelect()` SHALL display StairLightPi's pins as disabled in other usermod config pages.

#### Scenario: StairLightPi pin shows as occupied
- **WHEN** another usermod's config page loads and StairLightPi has GPIO 22 allocated
- **THEN** GPIO 22 SHALL appear disabled in the other usermod's pin dropdown
