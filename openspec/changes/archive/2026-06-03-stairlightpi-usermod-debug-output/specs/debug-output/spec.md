## ADDED Requirements

### Requirement: Per-iteration loop summary

The usermod SHALL print a summary line on every loop iteration when `WLED_DEBUG` is defined.

#### Scenario: Loop summary printed each iteration
- **WHEN** the usermod's `loop()` runs and `WLED_DEBUG` is defined
- **THEN** a `[StairLightPi]` line is printed showing current state, enabled flag, top/bottom trigger flags, isDark, isStable, and interrupt count

### Requirement: Trigger detection debug output

The usermod SHALL print debug information when trigger input states change.

#### Scenario: Trigger pin state change detected
- **WHEN** `updateTriggers()` detects a raw pin level change
- **THEN** a `[StairLightPi]` line is printed showing which trigger changed and the new raw level

#### Scenario: Trigger fired
- **WHEN** a trigger passes debounce and is acknowledged (`_topTriggerFired` or `_bottomTriggerFired` is set to true)
- **THEN** a `[StairLightPi]` line is printed indicating which trigger fired

### Requirement: State machine transition debug output

The usermod SHALL print debug information on every state machine transition.

#### Scenario: State transition logged
- **WHEN** `processStateMachine()` changes from one state to another
- **THEN** a `[StairLightPi]` line is printed showing old state, new state, and the trigger or condition that caused the transition

### Requirement: LDR sensor debug output

The usermod SHALL periodically print LDR debug information.

#### Scenario: LDR values printed periodically
- **WHEN** `readLDR()` runs and `WLED_DEBUG` is defined
- **THEN** every ~1 second, a `[StairLightPi]` line is printed showing raw ADC, smoothed value, threshold, hysteresis, isDark, isStable, and stable count

#### Scenario: Dark/stable state change logged
- **WHEN** `_isDark` or `_isStable` changes
- **THEN** a `[StairLightPi]` line is printed immediately showing the new state and the values that caused the change

### Requirement: Release build has no debug output

The debug output SHALL be compiled out entirely when `WLED_DEBUG` is not defined.

#### Scenario: No debug code in release
- **WHEN** firmware is compiled without `WLED_DEBUG`
- **THEN** no `[StairLightPi]` debug strings appear in the binary and no serial bandwidth is consumed
