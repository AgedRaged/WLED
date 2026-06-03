# Trigger Pull Configuration

## Purpose

Define the internal pull resistor configuration for trigger input pins to prevent floating pins and phantom trigger events.

## Requirements

### Requirement: Trigger pins SHALL use internal pull resistors
The system SHALL configure each trigger pin with an internal pull resistor to ensure a defined logic level when the pin is not being actively driven. Active-low pins (triggerActiveLevel = 0) SHALL use INPUT_PULLUP. Active-high pins (triggerActiveLevel = 1) SHALL use INPUT_PULLDOWN.

#### Scenario: Active-low trigger pin has pullup enabled
- **WHEN** TopTriggerActiveLevel or BottomTriggerActiveLevel is 0
- **THEN** the corresponding pin SHALL be configured with INPUT_PULLUP, defaulting to HIGH when floating

#### Scenario: Active-high trigger pin has pulldown enabled
- **WHEN** TopTriggerActiveLevel or BottomTriggerActiveLevel is 1
- **THEN** the corresponding pin SHALL be configured with INPUT_PULLDOWN, defaulting to LOW when floating

#### Scenario: No phantom triggers on floating active-high pin
- **WHEN** a trigger pin has triggerActiveLevel = 1 and the pin is not connected to any signal
- **THEN** the internal pulldown SHALL keep the pin at a stable LOW, preventing false trigger events
