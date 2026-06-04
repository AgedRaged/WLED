## Purpose

StairLightPi usermod SHALL reset its internal state machine when re-enabled, ensuring animations restart cleanly rather than resuming from the previous position.

## Requirements

### Requirement: Animation resets on usermod re-enablement

The StairLightPi usermod SHALL reset its internal state machine to initial conditions when transitioning from disabled to enabled state, ensuring animations restart cleanly from the beginning.

#### Scenario: Reset after disable during upwards animation
- **WHEN** 
  - The usermod is enabled and actively stepping upwards (state = ST_UPWARDS)
  - The usermod is disabled via WLED UI (enabled = false)
  - The usermod is re-enabled via WLED UI (enabled = true)
- **THEN** 
  - The state machine SHALL reset to initial conditions (equivalent to ST_INIT state)
  - The animation SHALL restart from the beginning (waiting for trigger in dark) upon next trigger event
  - All fade values SHALL be reset to 0 (off)
  - All timers (_stateStart, _stepStartTime, _fadeStart[], _allLitTime) SHALL be reset

#### Scenario: Reset after disable during downwards animation
- **WHEN** 
  - The usermod is enabled and actively stepping downwards (state = ST_DOWNWARDS)
  - The usermod is disabled via WLED UI (enabled = false)
  - The usermod is re-enabled via WLED UI (enabled = true)
- **THEN** 
  - The state machine SHALL reset to initial conditions (equivalent to ST_INIT state)
  - The animation SHALL restart from the beginning (waiting for trigger in dark) upon next trigger event
  - All fade values SHALL be reset to 0 (off)
  - All timers SHALL be reset

#### Scenario: Reset after disable during all-lit phase
- **WHEN** 
  - The usermod is enabled and in all-lit phase (state = ST_UPWARDS with all steps lit)
  - The usermod is disabled via WLED UI (enabled = false)
  - The usermod is re-enabled via WLED UI (enabled = true)
- **THEN** 
  - The state machine SHALL reset to initial conditions (equivalent to ST_INIT state)
  - The animation SHALL restart from the beginning (waiting for trigger in dark) upon next trigger event
  - All fade values SHALL be reset to 0 (off)
  - All timers SHALL be reset

#### Scenario: No false reset on first boot
- **WHEN** 
  - The device boots up with default configuration (enabled = true)
  - The state machine initializes normally through ST_INIT
- **THEN** 
  - The state machine SHALL NOT reset on the first loop() call
  - The animation SHALL flow normally through ST_INIT → ST_IDLE → ST_DARK (no redundant reset)

#### Scenario: No reset when continuously enabled
- **WHEN** 
  - The usermod remains enabled (enabled = true) throughout
  - Configuration parameters are changed and saved
- **THEN** 
  - The state machine SHALL NOT reset
  - The animation SHALL continue from its current state

#### Scenario: Reset clears all stale state including trigger flags
- **WHEN** 
  - The usermod is disabled during active animation with pending trigger events (_topTriggerFired = true, _allLitTime non-zero)
  - The usermod is re-enabled
- **THEN** 
  - All stale trigger flags SHALL be cleared
  - The all-lit timer SHALL be reset to 0
  - No false trigger SHALL fire immediately upon re-enter ST_DARK