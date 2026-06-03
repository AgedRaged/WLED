# LDR Sensor Configuration

## Purpose

Define the Light Dependent Resistor (LDR) sensor reading, smoothing, and light/dark detection with hysteresis and stability filtering.

## Requirements

### Requirement: LDR sensor reading

The system SHALL read an analog LDR sensor connected to a configurable ESP32 ADC pin (default: GPIO34 / ADC1_CH6). The raw ADC value SHALL be readable and reported.

#### Scenario: Read LDR value
- **WHEN** the system is running
- **THEN** it reads the ADC value from the configured LDR pin at a regular interval (default: 10 reads/second)

#### Scenario: ADC smoothing
- **WHEN** reading the LDR value
- **THEN** the system applies a moving average over the last N samples (configurable buffer length, default: 10) to reduce noise

### Requirement: Light/dark threshold with hysteresis

The system SHALL determine light/dark status using a configurable threshold with hysteresis:
- **LightLevelThreshold**: ADC value threshold for light/dark distinction (default: 175)
- **LightLevelHystUp**: Hysteresis above threshold before declaring "light" (default: 50)
- **LightLevelHystDn**: Hysteresis below threshold before declaring "dark" (default: 50)
- **LightLevelStableBufLen**: Number of consecutive consistent readings required to declare stability (default: 30)

#### Scenario: Dark detection
- **WHEN** the smoothed ADC value falls below (threshold - hysteresisDown)
- **THEN** the system reports "dark"

#### Scenario: Light detection
- **WHEN** the smoothed ADC value rises above (threshold + hysteresisUp)
- **THEN** the system reports "light"

#### Scenario: Stability requirement
- **WHEN** the light/dark status has been consistent for LightLevelStableBufLen consecutive readings
- **THEN** the system reports "stable"
- **WHEN** the status fluctuates
- **THEN** the system reports "not stable" and does not change state
