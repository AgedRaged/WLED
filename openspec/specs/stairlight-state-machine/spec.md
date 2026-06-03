# Stair Light State Machine

## Purpose

Define the finite state machine that controls stair lighting behavior, including state transitions, brightness levels, fade timing, and non-blocking operation.

## Requirements

### Requirement: Stair light state machine

The system SHALL implement a state machine for stair lighting with the following states: INIT, IDLE, DARK, UPWARDS, DOWNWARDS, TRANSITION.

- **INIT**: Initialization state on boot/reset — all LEDs off, trigger flags cleared
- **IDLE**: Waiting for dark condition — ambient light level displayed, waiting for darkness
- **DARK**: Ambient lighting active — low-level ambient light on all LEDs, waiting for trigger
- **UPWARDS**: Sequential upward lighting — steps light from bottom to top
- **DOWNWARDS**: Sequential downward lighting — steps light from top to bottom
- **TRANSITION**: Completion / timeout — fade to DARK state

Transitions:
- INIT → IDLE: after initialization
- IDLE → DARK: when LDR reports dark AND stable (debounced)
- DARK → UPWARDS: when top trigger activated AND upwards interrupt enabled
- DARK → DOWNWARDS: when bottom trigger activated AND downwards interrupt enabled
- DARK → IDLE: when LDR reports light AND stable
- UPWARDS → TRANSITION: after all steps lit OR after pause with no new trigger
- DOWNWARDS → TRANSITION: after all steps lit OR after pause with no new trigger
- TRANSITION → DARK: fade all LEDs to ambient level

#### Scenario: Boot sequence
- **WHEN** the ESP32 boots with the usermod enabled
- **THEN** all LEDs start OFF and the state machine enters INIT, then transitions to IDLE

#### Scenario: Dark room triggers upwards movement
- **WHEN** LDR reports dark AND stable AND top trigger is activated
- **THEN** the state machine transitions DARK → UPWARDS and lights steps sequentially from bottom to top

#### Scenario: Dark room triggers downwards movement
- **WHEN** LDR reports dark AND stable AND bottom trigger is activated
- **THEN** the state machine transitions DARK → DOWNWARDS and lights steps sequentially from top to bottom

#### Scenario: Bright room prevents stair lighting
- **WHEN** LDR reports light AND stable
- **THEN** the state machine stays in or returns to IDLE state and stair triggers are ignored

#### Scenario: Interrupt during upwards movement
- **WHEN** a new trigger is detected during UPWARDS state after completion pause
- **THEN** the state machine restarts UPWARDS or DOWNWARDS depending on trigger, up to MaxInterruptSeries limit

#### Scenario: Interrupt series limit reached
- **WHEN** MaxInterruptSeries consecutive triggers are detected
- **THEN** the state machine forces transition to DARK state regardless

### Requirement: Brightness levels

The system SHALL support three configurable brightness levels:
- AmbientLightLevel: dim light shown while in DARK state (default: 8)
- FullOnLevel: full brightness when step is triggered (default: 128)
- LightOffLevel: off/brightness when transitioning back to IDLE (default: 0)

All brightness levels SHALL be scaled by the WLED master brightness setting.

#### Scenario: Steps light at configured brightness
- **WHEN** a step is triggered during UPWARDS or DOWNWARDS
- **THEN** the step's LEDs fade from AmbientLightLevel to FullOnLevel

#### Scenario: Fade to off when bright
- **WHEN** LDR detects light and state transitions DARK → IDLE
- **THEN** all LEDs fade from AmbientLightLevel to LightOffLevel

### Requirement: Fade timing and pauses

The system SHALL support configurable timing parameters:
- PauseBetweenTwoStepsMS: delay between lighting consecutive steps (default: 0ms)
- ReversePauseTimeMS: pause after all steps are lit before checking for repeat triggers (default: 30000ms)

#### Scenario: Configurable step interval
- **WHEN** PauseBetweenTwoStepsMS is set to 500ms
- **THEN** each step lights 500ms after the previous step

#### Scenario: Pause at end before reverse
- **WHEN** all steps are lit in UPWARDS direction
- **THEN** the system waits ReversePauseTimeMS before checking for new triggers

### Requirement: Non-blocking operation

The state machine SHALL use non-blocking `millis()`-based timing throughout, with no calls to `delay()`.

#### Scenario: WLED main loop continues during stair lighting
- **WHEN** the stair light state machine is active
- **THEN** WLED's main loop continues to handle WiFi, UI, and other usermods without blocking
