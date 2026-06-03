## 1. Rename Usermod Artifacts

- [x] 1.1 Rename directory `usermods/stairlight_pi/` → `usermods/StairLightPi/`
- [x] 1.2 Rename files: `usermod_stairlight_pi.h` → `usermod_StairLightPi.h`, `usermod_stairlight_pi.cpp` → `usermod_StairLightPi.cpp`
- [x] 1.3 Rename class: `UsermodStairlightPi` → `UsermodStairLightPi` in the header
- [x] 1.4 Update `#include` path in `usermod_StairLightPi.cpp` to match new header name
- [x] 1.5 Update `library.json` if it references old paths/names
- [x] 1.6 Update `wled00/const.h` comment for `USERMOD_ID_STAIRLIGHT_PI` to reference `usermod_StairLightPi.h`
- [x] 1.7 Update `usermods/platformio_override.usermods.ini` if it references old directory path
- [x] 1.8 Search entire codebase for any remaining references to `stairlight_pi` (old directory) and `stairlight_pi_usermod` identifier and update them

## 2. Add Pin Dropdown Configuration

- [x] 2.1 Add `appendConfigData(Print& uiScript)` override in the header file
- [x] 2.2 Generate ESP32 pin dropdown options for `TopTriggerPin` (valid GPIOs: 0-5, 12-19, 21-23, 25-27, 32-39)
- [x] 2.3 Generate ESP8266 pin dropdown options for `TopTriggerPin` (valid GPIOs: 0-5, 12-16)
- [x] 2.4 Repeat for `BottomTriggerPin` and `LdrPin` pin dropdowns
- [x] 2.5 Verify no changes needed to `addToConfig()` / `readFromConfig()` — JSON keys remain the same

## 3. Add Info Tab Enable/Disable Toggle

- [x] 3.1 Add `addToJsonInfo()` override with toggle button HTML (power icon, enabled/disabled state)
- [x] 3.2 Add `readFromJsonState()` override to accept `{"StairLightPi":{"enabled":bool}}`
- [x] 3.3 Add `addToJsonState()` override to expose `{"StairLightPi":{"enabled":bool}}` in JSON state
- [x] 3.4 Verify `loop()` already checks `_enabled` flag (currently checks at line 493)

## 4. Write README Documentation

- [x] 4.1 Create `usermods/StairLightPi/README.md` with overview and parameter tables

## 5. Build Verification

- [x] 5.1 Run `npm ci && npm run build` to ensure web UI builds cleanly
- [x] 5.2 Run `npm test` to verify Node.js test suite passes
- [x] 5.3 Run `pio run -e esp32dev` to verify firmware compilation
