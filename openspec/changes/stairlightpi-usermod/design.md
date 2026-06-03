## Context

The existing StairLightPi system runs on a Raspberry Pi 3B with Python controlling SK6805 LEDs via neopixel library, 2 light barriers (GPIO), and an LDR via MCP3008 SPI ADC. The goal is to migrate all functionality to an ESP32-WROOM-32 running WLED firmware as a usermod, reusing the same hardware (light barriers directly on GPIO, LDR directly on ESP32 ADC, LEDs on a single data pin). The ESP32 has an integrated ADC, eliminating the need for the external MCP3008.

The usermod will implement the stair lighting state machine as a background process, leveraging WLED's segment system for stair step mapping and the WLED frontend for configuration and status display.

## Goals / Non-Goals

**Goals:**
- Port the StairLightPi state machine (IDLE → DARK → UPWARDS/DOWNWARDS → TRANSITION) to a WLED usermod
- Configurable GPIO pins for Top/Bottom trigger inputs (default: IO22, IO23) with selectable active level and debounce
- LDR reading via ESP32 internal ADC (default: IO34) with configurable threshold and hysteresis
- LED control via WLED segments (each stair step = one segment)
- Comprehensive configuration via WLED Usermod Config page
- LDR value and light/dark status in WLED Info page
- Non-blocking operation compatible with WLED's main loop

**Non-Goals:**
- 2D matrix or complex visual effects (use WLED's built-in effects for that)
- MQTT or external API integration (can be added later)
- Multi-string LED support (single LED string on IO16)
- The web-based effects (ColorWipe, Rainbow, Snake, etc.) from the old Python code — WLED has superior built-in effects
- PID control or autocalibration

## Decisions

1. **Standalone usermod (not user_fx)**
   - Creating a new usermod directory `usermods/stairlight_pi/` rather than adding to `user_fx`
   - StairLightPi is a custom application, not a general-purpose effect
   - Follows the pattern of other hardware usermods (SN_Photoresistor, BH1750, etc.)

2. **Usermod ID: next available (59)**
   - Current max is `USERMOD_ID_USER_FX` (58) in `const.h`
   - Use `USERMOD_ID_STAIRLIGHT_PI` (59)

3. **ADC direct on ESP32 (no MCP3008)**
   - ESP32 has built-in 12-bit ADC; the old system used MCP3008 via SPI because Raspberry Pi lacks analog inputs
   - ESP32 ADC on GPIO34 (ADC1_CH6) is sufficient for LDR with voltage divider
   - Use `analogRead()` or `analogReadMillivolts()` for reading

4. **State machine runs in loop() as non-blocking**
   - The usermod `loop()` method is called from WLED's main loop
   - All timing uses `millis()` comparisons (no `delay()`)
   - Debouncing implemented with timestamp-based state tracking

5. **Trigger inputs use digitalRead + timestamp debounce**
   - GPIO interrupts are possible but debouncing is simpler and more reliable with polling + timestamp
   - Polling in loop() at ~50Hz is sufficient for light barrier detection

6. **Stair step mapping via WLED segments**
   - User creates segments in WLED UI, one per stair step
   - Segments are identified by their order (first segment = step 0, second = step 1, etc.)
   - For fade effects, we write directly to pixels via `strip.setPixelColor()` and `strip.show()`
   - A "virtual segment" concept: we cache segment start/end indices at setup time

7. **Configuration stored in WLED cfg.json via standard usermod config**
   - Implements `addToConfig()` and `readFromConfig()` for persistence
   - All parameters exposed in Usermod Config page of WLED UI

8. **LDR displayed in Info page via addToJsonInfo()**
   - Reports raw ADC value and derived light/dark status

9. **Brightness levels mapped to white channel**
   - The SK6805 LEDs are GRBW; stair lighting is primarily white light
   - Use `strip.setPixelColor()` with RGBW values where white channel carries brightness
   - In WLED context, this means using color temperature white values

10. **Global brightness scaling**
    - The usermod should respect WLED's master brightness (`strip.globalBrightness`)
    - All stair light brightness levels (ambient, full-on, off) are scaled by master brightness

## Risks / Trade-offs

- **[Timing precision]** loop() timing depends on WLED main loop frequency → Use `millis()` comparisons; worst case a few ms jitter is acceptable for stair lighting
- **[Segment reconfiguration]** If user reconfigures segments while stair light is active → Detect segment count changes in loop() and restart state machine or update cached indices
- **[ADC noise]** ESP32 ADC is known to be noisy → Apply simple moving average or exponential smoothing over 5-10 samples
- **[Debounce reliability]** Light barriers may bounce on mechanical transitions → Configurable debounce (default 50ms) with stable state verification
- **[WiFi interference on ADC]** ESP32 ADC2 is used by WiFi; we use ADC1 (GPIO32-39) which is unaffected → LDR on GPIO34 (ADC1_CH6)
- **[Fade effect conflicts]** WLED effects may overwrite usermod pixel writes → Usermod should only be active when StairLight effect/mode is selected; document this limitation

## Open Questions

- Should the stair light usermod activate based on a WLED preset/effect selection, or should it always run in the background?
  - Decision: It should run as a background task that takes over segments when triggered, but integrate with WLED's mode system so user can disable it
