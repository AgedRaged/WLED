# Debug Output

## Purpose

Define the debug logging output for the StairLightPi usermod, including loop summary, trigger detection, state machine transitions, LDR sensor data, and conditional compilation.

## Requirements

### Requirement: Per-iteration loop summary

The usermod SHALL print a summary line when any tracked variable changes value and `WLED_DEBUG` is defined.

#### Scenario: No output when nothing changes
- **WHEN** the usermod's `loop()` runs and `WLED_DEBUG` is defined
- **THEN** the loop summary line is NOT printed if `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, and `_bottomTriggerFired` are all unchanged from the previous iteration

#### Scenario: Output on any variable change
- **WHEN** any of `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, or `_bottomTriggerFired` changes
- **THEN** a `[StairLightPi] loop: ...` line is printed with all current values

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

The usermod SHALL print LDR debug information only when `_isDark` or `_isStable` transitions.

#### Scenario: No periodic LDR output
- **WHEN** `readLDR()` runs and neither `_isDark` nor `_isStable` changes
- **THEN** no `[StairLightPi] LDR:` line is printed

#### Scenario: LDR output on dark transition
- **WHEN** `_isDark` changes from `false` to `true` or vice versa
- **THEN** a `[StairLightPi] LDR:` line is printed with raw, smoothed, thresholds, dark, stable, and count

#### Scenario: LDR output on stable transition
- **WHEN** `_isStable` changes while `_isDark` stays the same
- **THEN** a `[StairLightPi] LDR:` line is printed with the current values

### Requirement: Release build has no debug output

The debug output SHALL be compiled out entirely when `WLED_DEBUG` is not defined.

#### Scenario: No debug code in release
- **WHEN** firmware is compiled without `WLED_DEBUG`
- **THEN** no `[StairLightPi]` debug strings appear in the binary and no serial bandwidth is consumed
