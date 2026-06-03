# LDR Signal Invert

## Purpose

Define the LDR signal inversion feature that allows the user to invert the ADC signal interpretation for the light-dependent resistor sensor.

## Requirements

### Requirement: LDR invert config parameter
The system SHALL provide a boolean config parameter `LDRinvert` (default `false`) under the "LDR Sensor" section that inverts the ADC signal interpretation.

#### Scenario: Default is false
- **WHEN** a fresh config is loaded
- **THEN** `_ldrInvert` SHALL be `false`

#### Scenario: Invert enabled in config
- **WHEN** `LDRinvert` is set to `true` in saved config
- **THEN** `_ldrInvert` SHALL be `true`

### Requirement: Signal inversion in readLDR
When `_ldrInvert` is `true`, the smoothed LDR value SHALL be inverted (`4095 - val`) before comparison against the threshold.

#### Scenario: Invert off (default)
- **WHEN** `_ldrInvert == false` and `_ldrSmoothed == 4000` with threshold 2000
- **THEN** `_isDark` SHALL be `false` (4000 > 2000 = bright)

#### Scenario: Invert on
- **WHEN** `_ldrInvert == true` and `_ldrSmoothed == 100` with threshold 2000
- **THEN** the effective value SHALL be `4095 - 100 = 3995`, and `_isDark` SHALL be `false` (3995 > 2000 = bright)

### Requirement: Config serialization
`addToConfig()` SHALL include `LDRinvert` under the "LDR Sensor" section. `readFromConfig()` SHALL read it back with default `false`.

#### Scenario: LDRinvert in addToConfig
- **WHEN** `addToConfig()` is called
- **THEN** the JSON output SHALL contain `LDR Sensor.LDRinvert`

#### Scenario: LDRinvert in readFromConfig
- **WHEN** `readFromConfig()` reads config with `LDRinvert: true`
- **THEN** `_ldrInvert` SHALL be `true`
