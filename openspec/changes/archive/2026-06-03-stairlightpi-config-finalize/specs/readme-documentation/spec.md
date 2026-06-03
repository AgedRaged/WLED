## ADDED Requirements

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

## MODIFIED Requirements

### Requirement: README reflects renamed fields
The README.md SHALL list the config fields using the final names from the config-naming-consistency spec: `FadeAmbientOnOffTimeMs`, `TopTriggerDebounceMs`, `BottomTriggerDebounceMs`, `PauseBetweenStepsMs`, `FadeUpTimeMs`, and `FadeDownTimeMs`.

#### Scenario: README shows all new field names
- **WHEN** the README.md parameter tables are rendered
- **THEN** the tables SHALL use the updated field names as their Key column values
