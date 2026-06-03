# Animation Extension on Interrupt

## Purpose

Define the behavior for extending the all-lit phase when trigger interrupts fire during the StairLightPi state machine's movement sequence.

## Requirements

### Requirement: Triggers always fire when pin is configured
The `updateTriggers()` function SHALL set `_topTriggerFired` and `_bottomTriggerFired` regardless of the interrupt enable flags, as long as the corresponding pin is `>= 0`. The interrupt enable flags SHALL NOT gate trigger detection.

#### Scenario: Top trigger fires regardless of UpwardsInterruptEnable
- **WHEN** the top trigger pin is active after debounce and `_topTriggerPin >= 0`
- **THEN** `_topTriggerFired` SHALL be set to `true`, even if `_upwardsInterruptEnable == false`

#### Scenario: Bottom trigger fires regardless of DownwardsInterruptEnable
- **WHEN** the bottom trigger pin is active after debounce and `_bottomTriggerPin >= 0`
- **THEN** `_bottomTriggerFired` SHALL be set to `true`, even if `_downwardsInterruptEnable == false`

### Requirement: Interrupt extends all-lit timer
During the all-lit phase of `ST_UPWARDS` or `ST_DOWNWARDS`, when `_allLitTime` is tracking the wait for `_reversePauseTimeMS`:
- If a trigger fires and the corresponding interrupt enable is `true`, reset `_allLitTime = now` to extend the lit period
- If a trigger fires and the corresponding interrupt enable is `false`, ignore it (no extension)
- Clear both `_topTriggerFired` and `_bottomTriggerFired` after processing

#### Scenario: UpwardsInterruptEnable extends on top trigger
- **WHEN** in `ST_UPWARDS`, all steps are lit, `_upwardsInterruptEnable == true`, and `_topTriggerFired == true`
- **THEN** `_allLitTime` SHALL be reset to `now`, extending the lit period
- **AND** `_topTriggerFired` and `_bottomTriggerFired` SHALL be cleared

#### Scenario: DownwardsInterruptEnable extends on bottom trigger
- **WHEN** in `ST_DOWNWARDS`, all steps are lit, `_downwardsInterruptEnable == true`, and `_bottomTriggerFired == true`
- **THEN** `_allLitTime` SHALL be reset to `now`, extending the lit period

#### Scenario: Extension counts toward MaxInterruptSeries
- **WHEN** a trigger extends the all-lit timer
- **THEN** `_interruptCount` SHALL be incremented by 1

### Requirement: MaxInterruptSeries transitions to IDLE
When `_interruptCount >= _maxInterruptSeries` and a trigger fires during the all-lit phase, the state machine SHALL transition to `ST_IDLE` instead of extending. Direction reversal is removed — the system goes to idle and waits for a new trigger sequence from `ST_DARK`.

#### Scenario: Interrupt count exceeded transitions to IDLE
- **WHEN** `_interruptCount >= _maxInterruptSeries` and a trigger fires during the all-lit phase
- **THEN** the state SHALL change to `ST_IDLE`
- **AND** `_allLitTime` SHALL be reset to 0
- **AND** `_interruptCount` SHALL be reset to 0

### Requirement: Interrupt count resets on new animation
When entering `ST_UPWARDS` or `ST_DOWNWARDS` from `ST_DARK` (a fresh trigger), `_interruptCount` SHALL be reset to 0. The count is also inherited from the initial trigger — extensions during the current all-lit phase do not reset it.

#### Scenario: Counter reset on fresh trigger
- **WHEN** the state transitions from `ST_DARK` to `ST_UPWARDS` on a top trigger
- **THEN** `_interruptCount` SHALL be set to 0
