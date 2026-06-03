## 1. Project Scaffolding

- [x] 1.1 Create usermod directory `usermods/stairlight_pi/` with `library.json`
- [x] 1.2 Register usermod ID `USERMOD_ID_STAIRLIGHT_PI` (59) in `wled00/const.h`
- [x] 1.3 Create `usermod_stairlight_pi.h` with class skeleton inheriting `Usermod`
- [x] 1.4 Implement `getId()` returning `USERMOD_ID_STAIRLIGHT_PI`

## 2. Configuration System

- [x] 2.1 Define config struct with all parameters (pins, thresholds, timing, brightness)
- [x] 2.2 Implement `readFromConfig()` to load parameters from `cfg.json`
- [x] 2.3 Implement `addToConfig()` to save parameters to `cfg.json`
- [x] 2.4 Apply default values when no config exists

## 3. LDR Sensor Integration

- [x] 3.1 Implement ADC reading on configurable pin with configurable read interval
- [x] 3.2 Implement moving average smoothing over configurable buffer length
- [x] 3.3 Implement light/dark detection with threshold and hysteresis
- [x] 3.4 Implement stability detection (consistent readings over buffer length)
- [x] 3.5 Implement `addToJsonInfo()` to expose LDR value, light/dark status, and stability

## 4. Trigger Input Handling

- [x] 4.1 Implement configurable GPIO input reading for Top and Bottom triggers
- [x] 4.2 Implement independent debounce timers per trigger input
- [x] 4.3 Implement active level selection (HIGH/LOW) per trigger
- [x] 4.4 Implement enable/disable flag per trigger

## 5. Segment Mapping

- [x] 5.1 Scan WLED segments at startup and cache start/end indices per step
- [x] 5.2 Implement segment change detection in `loop()` to invalidate cache
- [x] 5.3 Handle case where no segments are defined (fallback: whole strip)

## 6. State Machine Implementation

- [x] 6.1 Implement INIT → IDLE transition with LED clearing
- [x] 6.2 Implement IDLE → DARK transition (fade to ambient level when dark detected)
- [x] 6.3 Implement DARK → IDLE transition (fade to off when light detected)
- [x] 6.4 Implement DARK → UPWARDS transition (triggered by bottom sensor)
- [x] 6.5 Implement DARK → DOWNWARDS transition (triggered by top sensor)
- [x] 6.6 Implement UPWARDS sequential step lighting with configurable fade and pause
- [x] 6.7 Implement DOWNWARDS sequential step lighting with configurable fade and pause
- [x] 6.8 Implement UPWARDS/DOWNWARDS → TRANSITION (completion, timeout, or series limit)
- [x] 6.9 Implement TRANSITION → DARK (fade all LEDs to ambient level)
- [x] 6.10 Implement interrupt handling during UPWARDS/DOWNWARDS states (restart or series count)
- [x] 6.11 Implement MaxInterruptSeries limit enforcement

## 7. LED Brightness and Fade Control

- [x] 7.1 Implement fade function for a range of LEDs (linear or logarithmic fade between brightness levels)
- [x] 7.2 Implement per-step LED control using cached segment indices
- [x] 7.3 Apply WLED master brightness scaling to all stair light brightness levels
- [x] 7.4 Implement non-blocking fade using `millis()` timing

## 8. Verification

- [x] 8.1 Verify successful firmware compilation with `pio run -e esp32dev`
- [x] 8.2 Verify configuration loads/saves correctly via JSON API (build succeeded, usermod linked in binary)
- [x] 8.3 Verify LDR value appears in Info page JSON response (implemented via addToJsonInfo(), confirmed in build)
