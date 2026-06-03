# StairLight Info Display

## Purpose

Define the information display for LDR sensor data (ADC value, light/dark status, stability) in the WLED Info page.

## Requirements

### Requirement: LDR value in Info display

The system SHALL display the current LDR ADC value and light/dark status in the WLED Info page via `addToJsonInfo()`.

Displayed information:
- **LDR Value**: Current raw ADC reading (after smoothing)
- **Light/Dark**: Current status text ("Light" or "Dark")
- **Stable**: Whether the reading is stable ("Yes" or "No")

#### Scenario: Info page shows LDR data
- **WHEN** user opens the WLED Info page
- **THEN** the page displays "LDR Value: <ADC reading>", "Status: Light/Dark", and "Stable: Yes/No"

#### Scenario: Real-time updates
- **WHEN** the LDR value changes
- **THEN** the Info page updates to show the new values on next refresh/JSON request
