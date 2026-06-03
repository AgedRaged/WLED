# StairLight Usermod Configuration

## Purpose

Define the Usermod configuration interface in WLED for all StairLightPi parameters, including segment mapping for stair steps.

## Requirements

### Requirement: Usermod configuration via WLED UI

The system SHALL expose all configurable parameters through WLED's standard Usermod configuration interface (wled00/data/usermod_config.htm or the settings page). Parameters SHALL be stored persistently in `cfg.json` via `addToConfig()` / `readFromConfig()`.

Configurable parameters:
- **TopTriggerPin**: GPIO pin for top trigger (default: 22, range: 0-39)
- **BottomTriggerPin**: GPIO pin for bottom trigger (default: 23, range: 0-39)
- **TopTriggerActiveLevel**: 0=LOW active, 1=HIGH active (default: 0)
- **BottomTriggerActiveLevel**: 0=LOW active, 1=HIGH active (default: 0)
- **TopDebounceMs**: Debounce time in ms for top trigger (default: 50, range: 5-1000)
- **BottomDebounceMs**: Debounce time in ms for bottom trigger (default: 50, range: 5-1000)
- **UpwardsInterruptEnable**: Enable upward trigger processing (default: 1, range: 0-1)
- **DownwardsInterruptEnable**: Enable downward trigger processing (default: 1, range: 0-1)
- **LdrPin**: GPIO pin for LDR ADC (default: 34, range: 32-39)
- **LightLevelThreshold**: ADC threshold for light/dark (default: 175, range: 0-4095)
- **LightLevelHystUp**: Hysteresis above threshold (default: 50, range: 0-500)
- **LightLevelHystDn**: Hysteresis below threshold (default: 50, range: 0-500)
- **LightLevelStableBufLen**: Readings for stability (default: 30, range: 1-100)
- **LightLevelReadoutsPerSecond**: LDR read frequency (default: 10, range: 1-100)
- **PauseBetweenTwoStepsMS**: Delay between step lighting (default: 0, range: 0-10000)
- **ReversePauseTimeMS**: Pause after all steps lit (default: 30000, range: 0-120000)
- **MaxInterruptSeries**: Max consecutive triggers before forced DARK (default: 100, range: 1-255)
- **AmbientLightLevel**: Ambient brightness in DARK state (default: 8, range: 0-255)
- **FullOnLevel**: Full brightness when triggered (default: 128, range: 0-255)
- **LightOffLevel**: Off brightness level (default: 0, range: 0-255)

#### Scenario: Save configuration
- **WHEN** user modifies parameters in the Usermod Config page and saves
- **THEN** the parameters are persisted to cfg.json and take effect immediately

#### Scenario: Load configuration on boot
- **WHEN** the ESP32 boots
- **THEN** all parameters are loaded from cfg.json before the usermod starts operating

#### Scenario: Default values
- **WHEN** no configuration is stored (first boot)
- **THEN** all parameters use their documented default values

### Requirement: Segment mapping for stair steps

The system SHALL use WLED segments to define stair steps. Each segment represents one step. The order of segments defines the step order (segment 0 = step 0 / bottom, segment 1 = step 1, etc.).

#### Scenario: Segments define steps
- **WHEN** the user creates N segments of appropriate lengths
- **THEN** the system uses segment 0 as the first (bottom) step, segment 1 as the second step, etc.

#### Scenario: Segment change detection
- **WHEN** the user modifies segments (adds/removes/reorders) while the usermod is active
- **THEN** the system detects the change and updates its cached segment indices
