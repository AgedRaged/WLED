# StairLightPi Usermod

Implements a stair lighting state machine for WLED. Controls LED strips arranged across stair steps, with top/bottom PIR trigger inputs and ambient light sensing via LDR.

## WLED Prerequisites

For the stair animation to work correctly, the following WLED setup is required:

- **Segment count** MUST equal the number of stair steps. Create one segment per step in the LED Preferences page.
- **Segment order**: Segment 0 MUST be the lowest (first) step, the last segment MUST be the highest (top) step. Segments must be ordered from bottom to top in physical stair order.
- **Master ON** switch MUST be active.
- **Master Brightness** MUST be greater than 0.
- **Usermod enabled**: The usermod MUST be enabled via the Config page `enabled` checkbox or the Info tab toggle button (`/json/state`).
- **Overlay**: The usermod's `handleOverlayDraw()` renders stair pixels automatically — no manual overlay configuration is needed.
- **Animation Color**: The stair animation uses the primary color (`colors[0]`) from segment 0. Set any color via the WLED color wheel — no extra configuration needed. If no segments are defined, the animation falls back to warm white.

## Configuration Parameters

### Trigger Inputs

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `TopTriggerpin` | int8_t | -1 | -1 or valid GPIO | Pin for top-of-stairs PIR sensor. Use `-1` to disable. |
| `BottomTriggerpin` | int8_t | -1 | -1 or valid GPIO | Pin for bottom-of-stairs PIR sensor. Use `-1` to disable. |
| `TopTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Active level for top trigger. Dropdown selector. |
| `BottomTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Active level for bottom trigger. Dropdown selector. |
| `TopTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Debounce time for top trigger (ms) |
| `BottomTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Debounce time for bottom trigger (ms) |
| `ExtendReversePauseTimeOnTopTrigger` | bool | true | true, false | When enabled, a top trigger during the all-lit phase resets the all-lit pause timer and counts toward `MaxInterruptSeries`. |
| `ExtendReversePauseTimeOnBtmTrigger` | bool | true | true, false | When enabled, a bottom trigger during the all-lit phase resets the all-lit pause timer and counts toward `MaxInterruptSeries`. |

### LDR Sensor

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `Ldrpin` | int8_t | -1 | -1 or valid GPIO | Analog input pin for LDR. Use `-1` to disable. |
| `LightLevelThreshold` | uint16_t | 175 | 0–4095 | Light level threshold for dark detection. Clamped to ADC range. |
| `LightLevelHystUp` | uint16_t | 50 | 0–4095 | Hysteresis when light level rises. Clamped to ADC range. |
| `LightLevelHystDn` | uint16_t | 50 | 0–4095 | Hysteresis when light level drops. Clamped to ADC range. |
| `LightLevelStableBufLen` | uint8_t | 30 | 1–32 | Consecutive stable readings before accepting state change |
| `LightLevelReadoutsPerSecond` | uint8_t | 10 | 1–100 | LDR sampling rate (Hz) |
| `LDRinvert` | bool | false | true, false | Invert ADC signal interpretation. Set to `true` when LDR is wired to GND (brighter = lower ADC value). |

### Timing

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `PauseBetweenStepsMs` | uint16_t | 0 | 0–30000 | Delay between lighting each step (ms) |
| `ReversePauseTimeMS` | uint16_t | 30000 | 0–65535 | Time all steps stay lit before reversing (ms) |
| `MaxInterruptSeries` | uint8_t | 100 | 0–255 | Max interrupt events during all-lit phase before transitioning directly to idle |
| `FadeUpTimeMs` | uint16_t | 300 | 0–60000 | Fade-in duration per step (ms) |
| `FadeDownTimeMs` | uint16_t | 300 | 0–60000 | Fade-out duration per step (ms) |
| `FadeAmbientOnOffTimeMs` | uint16_t | 800 | 0–60000 | Fade duration for transitions between fully off (0) and ambient level. Uses smoothstep easing for natural feel. (ms) |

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

## Updating from Upstream WLED

This branch contains custom changes on top of the official WLED firmware.
To pull new WLED updates while keeping your modifications:

```bash
# Switch to main branch
git checkout main

# Pull latest upstream changes
git pull origin main

# Switch back to your feature branch
git checkout stairlightpi

# Merge upstream changes into your branch
git merge main

# Push to your fork
git push agedraged stairlightpi
```

If merge conflicts occur, resolve them, then `git add .` and `git commit`.

**Setup notes:**
- Remote `origin` points to the official WLED repo (fetch only — push is disabled)
- Remote `agedraged` points to your personal fork (default push target)
- Always work in the `stairlightpi` branch, keep `main` clean for upstream merges
