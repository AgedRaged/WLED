# Trigger Input Configuration

## Purpose

Define the configurable trigger input pins (Top and Bottom) with debounce mechanism for detecting stair movement direction.

## Requirements

### Requirement: Configurable trigger input pins

The system SHALL allow configuration of two trigger inputs (Top and Bottom) with the following parameters:
- **Pin number**: GPIO pin selection for each trigger (default Top: 22, Bottom: 23)
- **Active level**: HIGH or LOW active (default: LOW — since hardware uses low-active light barriers)
- **Debounce time**: Configurable debounce in milliseconds per trigger (default: 50ms)
- **Interrupt enable**: Enable/disable each trigger independently (default: both enabled)

#### Scenario: Configure Top trigger pin
- **WHEN** user sets Top trigger pin to GPIO22 and Active Level to LOW
- **THEN** the system reads GPIO22 and triggers on a LOW state (after debounce)

#### Scenario: Configure Bottom trigger pin
- **WHEN** user sets Bottom trigger pin to GPIO23 and Active Level to LOW
- **THEN** the system reads GPIO23 and triggers on a LOW state (after debounce)

#### Scenario: Disable a trigger
- **WHEN** user disables the UpwardsInterruptEnable setting
- **THEN** the Top trigger input is ignored and cannot trigger UPWARDS movement

### Requirement: Debounce mechanism

Each trigger input SHALL have an independent debounce mechanism. A trigger is only considered activated when its state is stable for the configured debounce duration.

#### Scenario: Trigger noise is filtered
- **WHEN** a trigger pin transitions to active level for less than the debounce time
- **THEN** the transition is ignored and no trigger event is generated

#### Scenario: Trigger is registered after debounce
- **WHEN** a trigger pin maintains active level for the full debounce duration
- **THEN** a trigger event is generated and the state machine responds accordingly
