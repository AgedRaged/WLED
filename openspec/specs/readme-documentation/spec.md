# README Documentation

## Purpose

Define the documentation requirements for the StairLightPi README, including accurate field names, detailed behavior descriptions for interrupt settings, and WLED prerequisites documentation.

## Requirements

### Requirement: README reflects renamed fields
The README.md SHALL list the config fields using the final names from the config-naming-consistency spec: `FadeAmbientOnOffTimeMs`, `TopTriggerDebounceMs`, `BottomTriggerDebounceMs`, `PauseBetweenStepsMs`, `FadeUpTimeMs`, and `FadeDownTimeMs`.

#### Scenario: README shows all new field names
- **WHEN** the README.md parameter tables are rendered
- **THEN** the tables SHALL use the updated field names as their Key column values

### Requirement: README explains interrupt enable behavior
The README.md SHALL expand the descriptions of `UpwardsInterruptEnable` and `DownwardsInterruptEnable` to explain the exact behavior when a trigger fires during an active movement sequence, including how direction reversal works and how `MaxInterruptSeries` limits repeated interruptions.

#### Scenario: UpwardsInterruptEnable description
- **WHEN** a user reads the README.md Trigger Inputs table
- **THEN** the `UpwardsInterruptEnable` description SHALL state that when enabled, a bottom trigger during an upward sequence causes the movement to reverse to downwards; when disabled, bottom triggers are ignored during upward movement

#### Scenario: DownwardsInterruptEnable description
- **WHEN** a user reads the README.md Trigger Inputs table
- **THEN** the `DownwardsInterruptEnable` description SHALL state that when enabled, a top trigger during a downward sequence causes the movement to reverse to upwards; when disabled, top triggers are ignored during downward movement

### Requirement: README documents WLED prerequisites
The README.md SHALL include a new section titled "WLED Prerequisites" that documents the required WLED setup for the animation to work correctly.

#### Scenario: Prerequisites section exists
- **WHEN** a user reads the README.md
- **THEN** there SHALL be a section titled "WLED Prerequisites" containing:
  - The number of WLED segments MUST equal the number of stair steps
  - Segment 0 is the lowest step (first to light in UPWARDS direction)
  - The last segment is the highest step (first to light in DOWNWARDS direction)
  - Segments MUST be ordered from bottom to top in physical stair order
  - Master ON switch MUST be active
  - Master Brightness MUST be greater than 0
  - The usermod MUST be enabled (via Config page `enabled` checkbox or JSON API)
  - The usermod's `handleOverlayDraw()` automatically renders stair pixels — no manual overlay configuration is needed
