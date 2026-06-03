## ADDED Requirements

### Requirement: Loop summary prints only on state change

The per-iteration loop summary SHALL only print when any tracked variable changes value.

#### Scenario: No output when nothing changes
- **WHEN** the usermod's `loop()` runs and `WLED_DEBUG` is defined
- **THEN** the loop summary line is NOT printed if `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, and `_bottomTriggerFired` are all unchanged from the previous iteration

#### Scenario: Output on any variable change
- **WHEN** any of `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, or `_bottomTriggerFired` changes
- **THEN** a `[StairLightPi] loop: ...` line is printed with all current values

### Requirement: LDR prints only on dark or stable transition

The LDR debug output SHALL only print when `_isDark` or `_isStable` transitions.

#### Scenario: No periodic LDR output
- **WHEN** `readLDR()` runs and neither `_isDark` nor `_isStable` changes
- **THEN** no `[StairLightPi] LDR:` line is printed

#### Scenario: LDR output on dark transition
- **WHEN** `_isDark` changes from `false` to `true` or vice versa
- **THEN** a `[StairLightPi] LDR:` line is printed with raw, smoothed, thresholds, dark, stable, and count

#### Scenario: LDR output on stable transition
- **WHEN** `_isStable` changes while `_isDark` stays the same
- **THEN** a `[StairLightPi] LDR:` line is printed with the current values
