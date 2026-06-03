## 1. Restructure addToConfig with grouped JSON

- [x] 1.1 Reorder `addToConfig()` to put `enabled` as the first field
- [x] 1.2 Create nested `Trigger` group object with trigger pin, active level, debounce, and interrupt enable fields
- [x] 1.3 Create nested `LDR Sensor` group object with LDR pin and light level fields
- [x] 1.4 Create nested `Timing` group object with pause, reverse pause, max interrupt series, and fade timing fields
- [x] 1.5 Create nested `Brightness` group object with ambient, full-on, and light-off level fields

## 2. Update readFromConfig for nested structure

- [x] 2.1 Update all `getJsonValue()` calls to read from the new nested JSON group paths (e.g., `top["Trigger"][F("TopTriggerPin")]`)
- [x] 2.2 Verify `_enabled` reads correctly from the top level (not nested)

## 3. Update appendConfigData for grouped field names

- [x] 3.1 Change field name strings to include group prefixes: `Trigger:TopTriggerPin`, `Trigger:BottomTriggerPin`, `LDR Sensor:LdrPin`

## 4. Fix first-step delay in state machine

- [x] 4.1 In `ST_UPWARDS`, when `_currentStep < 0`, call `fadeStep(0, _fullOnLevel)` immediately and set `_currentStep = 0` without setting `_stepStartTime` (or set it such that the pause check passes immediately)
- [x] 4.2 In `ST_DOWNWARDS`, when `_currentStep < 0`, call `fadeStep(lastStep, _fullOnLevel)` immediately and set `_currentStep = lastStep` without setting `_stepStartTime`

## 5. Build and verify

- [x] 5.1 Run `npm run build` to regenerate web UI headers
- [x] 5.2 Run `npm test` to verify no regressions
- [x] 5.3 Run `pio run -e esp32dev` to verify firmware compilation
