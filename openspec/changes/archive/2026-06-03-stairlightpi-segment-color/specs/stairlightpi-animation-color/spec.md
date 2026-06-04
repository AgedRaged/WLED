## ADDED Requirements

### Requirement: Animation uses segment 0 primary color

The StairLightPi usermod SHALL use the primary color from WLED segment 0 (`col[0]`) for the stair animation instead of hardcoded warm-white.

#### Scenario: Default color from color wheel
- **WHEN** a user sets a color on segment 0 via the WLED UI color wheel
- **THEN** the stair animation SHALL display in that color

#### Scenario: Color persists across usermod toggle
- **WHEN** a user disables and re-enables the StairLightPi usermod
- **THEN** the animation SHALL continue using the same segment 0 color

#### Scenario: Gamma correction applied
- **WHEN** WLED `gammaCorrectCol` is true
- **THEN** the animation color SHALL be gamma-corrected via `gamma32inv()`

### Requirement: Fallback for missing segment 0

If segment 0 is not available (no segments defined), the animation SHALL fall back to warm-white.

#### Scenario: No segments on first boot
- **WHEN** strip has 0 segments
- **THEN** animation uses warm-white (`RGBW32(0,0,0,255)`)
