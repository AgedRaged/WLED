## Why

Replace the Python-based StairLightPi system running on a Raspberry Pi 3B with a WLED usermod on ESP32, reusing existing hardware (2 light barriers, LDR, SK6805 LEDs) and eliminating the Raspberry Pi dependency. This enables simpler hardware, lower power consumption, and integration with the WLED ecosystem.

## What Changes

- New usermod `usermod_stairlight_pi.h` implementing the stair lighting state machine
- GPIO pin configuration for Top and Bottom trigger inputs (configurable pin, active level, debounce)
- LDR (ADC) reading on configurable pin with configurable threshold for light/dark detection
- LED string control via WLED segments (each stair step maps to a segment)
- Usermod config page in WLED UI for all parameters
- LDR value and light/dark status displayed in WLED info section
- State machine: IDLE → DARK → UPWARDS/DOWNWARDS with configurable fade, timing, and interrupt handling

## Capabilities

### New Capabilities

- `stairlight-state-machine`: Core stair lighting state machine with configurable brightness levels, fade timing, pause between steps, interrupt series handling
- `trigger-input-config`: Configurable GPIO trigger inputs with pin selection, active level (high/low), and debounce time
- `ldr-sensor-config`: LDR sensor integration with configurable ADC pin, threshold, and hysteresis for light/dark detection
- `stairlight-usermod-config`: WLED frontend configuration UI for all stair light parameters
- `stairlight-info-display`: WLED info section showing LDR ADC value and light/dark status

### Modified Capabilities

*(none — no existing specs are changed)*

## Impact

- New usermod files: `usermods/stairlight_pi/usermod_stairlight_pi.h`, `usermods/stairlight_pi/library.json`
- Configuration registration in `const.h` for usermod ID
- No breaking changes to existing WLED functionality
- Leverages existing WLED segment system for stair step mapping
