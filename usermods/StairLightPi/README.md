# StairLightPi Usermod

Implements a stair lighting state machine for WLED. Controls LED strips arranged across stair steps, with top/bottom PIR trigger inputs and ambient light sensing via LDR.

## Configuration Parameters

### Trigger Inputs

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `TopTriggerpin` | int8_t | 22 | -1 or valid GPIO | Pin for top-of-stairs PIR sensor. Use `-1` to disable. |
| `BottomTriggerpin` | int8_t | 23 | -1 or valid GPIO | Pin for bottom-of-stairs PIR sensor. Use `-1` to disable. |
| `TopTriggerActiveLevel` | int8_t | 0 | 0 (LOW), 1 (HIGH) | Active level for top trigger |
| `BottomTriggerActiveLevel` | int8_t | 0 | 0 (LOW), 1 (HIGH) | Active level for bottom trigger |
| `TopDebounceMs` | uint16_t | 50 | 0–65535 | Debounce time for top trigger (ms) |
| `BottomDebounceMs` | uint16_t | 50 | 0–65535 | Debounce time for bottom trigger (ms) |
| `ExtendReversePauseTimeOnTopTrigger` | bool | true | true, false | When enabled, a top trigger during the all-lit phase resets the all-lit pause timer and counts toward `MaxInterruptSeries`. |
| `ExtendReversePauseTimeOnBtmTrigger` | bool | true | true, false | When enabled, a bottom trigger during the all-lit phase resets the all-lit pause timer and counts toward `MaxInterruptSeries`. |

### LDR Sensor

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `Ldrpin` | int8_t | 34 | Valid GPIO | Analog input pin for LDR |
| `LightLevelThreshold` | uint16_t | 175 | 0–4095 | Light level threshold for dark detection |
| `LightLevelHystUp` | uint16_t | 50 | 0–4095 | Hysteresis when light level rises |
| `LightLevelHystDn` | uint16_t | 50 | 0–4095 | Hysteresis when light level drops |
| `LightLevelStableBufLen` | uint8_t | 30 | 1–255 | Consecutive stable readings before accepting state change |
| `LightLevelReadoutsPerSecond` | uint8_t | 10 | 1–255 | LDR sampling rate (Hz) |
| `LDRinvert` | bool | false | true, false | Invert ADC signal interpretation. Set to `true` when LDR is wired to GND (brighter = lower ADC value). |

### Timing

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `PauseBetweenTwoStepsMS` | uint16_t | 0 | 0–65535 | Delay between lighting each step (ms) |
| `ReversePauseTimeMS` | uint16_t | 30000 | 0–65535 | Time all steps stay lit before reversing (ms) |
| `MaxInterruptSeries` | uint8_t | 100 | 0–255 | Max interrupt events during all-lit phase before transitioning directly to idle |
| `FadeUpTimeMs` | uint16_t | 300 | 0–65535 | Fade-in duration per step (ms) |
| `FadeDownTimeMs` | uint16_t | 300 | 0–65535 | Fade-out duration per step (ms) |
| `FadeOffTimeMs` | uint16_t | 800 | 0–65535 | Fade duration for transitions to/from fully off (0↔ambient). Uses smoothstep easing for natural feel. (ms) |

### Brightness Levels

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `AmbientLightLevel` | uint8_t | 8 | 0–255 | Brightness when in ambient/dark state |
| `FullOnLevel` | uint8_t | 128 | 0–255 | Brightness when a step is fully lit |
| `LightOffLevel` | uint8_t | 0 | 0–255 | Brightness when lights are off |

## JSON API

### State

`{"StairLightPi":{"enabled":true|false,"InterruptCount":0}}`

Toggle the usermod on/off via `/json/state` or the Info tab button. `InterruptCount` is a runtime counter of interrupt events during the all-lit phase, available for state monitoring.
