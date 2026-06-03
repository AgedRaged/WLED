# StairLightPi Config Usermod

## Purpose

Define the configuration persistence for the StairLightPi usermod, including configurable fade timing, enabled flag persistence, and runtime toggling.

## Requirements

### Requirement: StairLightPi usermod exposes fade timing in config

The `UsermodStairLightPi` class SHALL expose `FadeUpTime` (uint16_t, ms, default 300) and `FadeDownTime` (uint16_t, ms, default 300) in both `addToConfig()` and `readFromConfig()`.

#### Scenario: FadeUpTime persists across reboot
- **WHEN** user sets `FadeUpTime` to `500` in Usermod Config and saves
- **THEN** `cfg.json` contains `"StairLightPi":{"FadeUpTime":500,...}`
- **AND** after reboot, `readFromConfig()` restores `_fadeUpTime` to `500`

#### Scenario: FadeDownTime persists across reboot
- **WHEN** user sets `FadeDownTime` to `1000` in Usermod Config and saves
- **THEN** `cfg.json` contains `"StairLightPi":{"FadeDownTime":1000,...}`
- **AND** after reboot, `readFromConfig()` restores `_fadeDownTime` to `1000`

#### Scenario: Default values match current behavior
- **WHEN** no config entry exists for `FadeUpTime` or `FadeDownTime` (fresh install or upgrade)
- **THEN** `readFromConfig()` uses default `300` for both
- **AND** `processFades()` behaves identically to the current hardcoded `300` behavior

### Requirement: processFades() uses configurable fade times

The `processFades()` function SHALL use `_fadeUpTime` when brightness is increasing and `_fadeDownTime` when brightness is decreasing, instead of the hardcoded `300`.

#### Scenario: FadeUpTime controls brightness increase
- **WHEN** `_fadeTarget[s] > _fadeBrightness[s]` (step needs to brighten)
- **THEN** the fade duration SHALL be `_fadeUpTime` milliseconds

#### Scenario: FadeDownTime controls brightness decrease
- **WHEN** `_fadeTarget[s] < _fadeBrightness[s]` (step needs to dim)
- **THEN** the fade duration SHALL be `_fadeDownTime` milliseconds

#### Scenario: No change at target brightness
- **WHEN** `_fadeBrightness[s] == _fadeTarget[s]`
- **THEN** the step SHALL be skipped (no fade calculation), regardless of `_fadeUpTime`/`_fadeDownTime` values

### Requirement: Enabled flag persists in config

The `UsermodStairLightPi` class SHALL include `enabled` (bool, default true) in `addToConfig()` and `readFromConfig()`.

#### Scenario: Enabled checkbox appears in Usermod Config
- **WHEN** user navigates to Config → Usermod in the web UI
- **THEN** a checkbox labeled `Enabled` appears under the `StairLightPi` section
- **AND** the checkbox reflects the current `enabled` state

#### Scenario: Enabled state persists across reboot
- **WHEN** user unchecks `Enabled` in Usermod Config and saves
- **THEN** `cfg.json` contains `"StairLightPi":{"enabled":false,...}`
- **AND** after reboot, `readFromConfig()` restores `enabled` to `false`
- **AND** the usermod's `loop()` returns early (no stair operation)

#### Scenario: Enabled default is true
- **WHEN** no config entry exists for `enabled` (fresh install or upgrade)
- **THEN** `readFromConfig()` uses default `true`
- **AND** the usermod operates normally after boot

### Requirement: Runtime toggling still works

The existing `addToJsonState()` and `readFromJsonState()` for `enabled` SHALL continue to function for real-time toggling from the Info tab.

#### Scenario: Info tab toggle works concurrently with config
- **WHEN** user toggles `enabled` via Info tab button (calls `readFromJsonState`)
- **THEN** the runtime `enabled` flag updates immediately
- **AND** the config value in `cfg.json` is NOT updated until user explicitly saves config
- **AND** on next config save, the runtime value is written to config
