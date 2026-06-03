## ADDED Requirements

### Requirement: README reflects renamed fields
The README.md SHALL list the config fields `FadeUpTimeMs` and `FadeDownTimeMs` instead of the old names `FadeUpTime` and `FadeDownTime`.

#### Scenario: README shows new field names
- **WHEN** the README.md Timing table is rendered
- **THEN** the fade fields SHALL be listed as `FadeUpTimeMs` and `FadeDownTimeMs`

### Requirement: README explains interrupt enable behavior
The README.md SHALL expand the descriptions of `UpwardsInterruptEnable` and `DownwardsInterruptEnable` to explain the exact behavior when a trigger fires during an active movement sequence, including how direction reversal works and how `MaxInterruptSeries` limits repeated interruptions.

#### Scenario: UpwardsInterruptEnable description
- **WHEN** a user reads the README.md Trigger Inputs table
- **THEN** the `UpwardsInterruptEnable` description SHALL state that when enabled, a bottom trigger during an upward sequence causes the movement to reverse to downwards; when disabled, bottom triggers are ignored during upward movement

#### Scenario: DownwardsInterruptEnable description
- **WHEN** a user reads the README.md Trigger Inputs table
- **THEN** the `DownwardsInterruptEnable` description SHALL state that when enabled, a top trigger during a downward sequence causes the movement to reverse to upwards; when disabled, top triggers are ignored during downward movement
