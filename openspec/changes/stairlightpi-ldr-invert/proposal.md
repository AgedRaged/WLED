## Why

The LDR dark/bright detection assumes that higher ADC values mean brighter light (LDR connected to VCC). When the LDR is connected to GND instead, the signal inverts — higher brightness produces lower ADC values. Currently there is no way to configure this, so users must rewire their hardware.

## What Changes

- Add a config boolean `LDRinvert` (default false) to the LDR Sensor section
- When enabled, invert the `_ldrSmoothed` value before threshold comparison (`effective = 4095 - _ldrSmoothed`)
- The checkbox appears in the Usermod Setup page automatically (framework renders booleans as checkboxes)
- Update README with the new parameter

## Capabilities

### New Capabilities
- `ldr-signal-invert`: Configurable inversion of the LDR ADC signal interpretation via a boolean flag, allowing both VCC-to-GND and GND-to-LDR wiring without hardware changes.

### Modified Capabilities
*(none)*

## Impact

- **Files**: `usermods/StairLightPi/usermod_StairLightPi.h` (add member var, update `readLDR()`, `addToConfig()`, `readFromConfig()`), `usermods/StairLightPi/README.md`
- **Behavior**: When `LDRinvert = true`, the effective smoothed value is `4095 - _ldrSmoothed` before comparison — inverting the dark/bright interpretation
