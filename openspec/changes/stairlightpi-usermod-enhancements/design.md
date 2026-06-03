## Context

The StairLightPi usermod is fully functional (state machine, LDR, triggers, segment mapping, config persistence). However, it has three UX gaps: (1) GPIO pins are configured via raw number input fields, which is error-prone; (2) the usermod cannot be disabled from the Info tab; (3) there is no README for end-users. Additionally, the directory name `stairlight_pi` uses underscores while the display name is `StairLightPi`, which is inconsistent.

## Goals / Non-Goals

**Goals:**
- Rename directory, files, and class to `StairLightPi` (no underscores) and update all references in the codebase
- Replace raw number inputs for `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin` with dropdown selects showing valid GPIO options
- Add an enable/disable toggle button in the Info tab that calls `readFromJsonState()`
- Provide a `README.md` with all config parameters, valid ranges, defaults, and descriptions

**Non-Goals:**
- No changes to the state machine logic or timing behavior
- No changes to the JSON config keys (backward-compatible)
- No changes to the usermod ID (remains `USERMOD_ID_STAIRLIGHT_PI = 59`)

## Decisions

1. **Directory rename: `stairlight_pi/` → `StairLightPi/`**
   - Matches the existing display name `"StairLightPi"` and WLED naming conventions for usermod directories
   - Requires updating the `#include` path in the `.cpp` file
   - Requires updating `platformio_override.usermods.ini` if the directory is referenced by path (auto-discovery by PlatformIO reads directory name — verify)

2. **Class rename: `UsermodStairlightPi` → `UsermodStairLightPi`**
   - Consistent naming: class name matches the display name casing
   - The `REGISTER_USERMOD(stairlight_pi_usermod)` instance and macro string can stay lowercase (no public API change); alternatively rename to `stairLightPi_usermod`

3. **Pin dropdown via `appendConfigData()`**
   - Following the audioreactive pattern: `appendConfigData(Print& uiScript)` generates JavaScript that calls `addDropdown()` / `addOption()`
   - For GPIO pin selection, list the commonly available GPIO pins for ESP32 (0-39 excluding 6-11 which are flash pins, and 20, 24, 28-31 which don't exist) and ESP8266 (0-16 excluding 6-11, 0-1 used for serial)
   - Use `#ifdef ARDUINO_ARCH_ESP32` to generate different pin lists per platform
   - JSON config keys remain `TopTriggerPin`, `BottomTriggerPin`, `LdrPin` — fully backward-compatible

4. **Info tab toggle via `addToJsonInfo()` + `readFromJsonState()`**
   - Follow the exact pattern from `PIR_sensor_switch` and `audioreactive` usermods
   - `addToJsonInfo()`: insert a button with `onclick="requestJson({StairLightPi:{enabled:false}})"` (or `:true`) and the power icon `&#xe08f;` with `icons on`/`icons off` class
   - `readFromJsonState()`: parse `root["StairLightPi"]["enabled"]` as bool and set `_enabled`
   - `addToJsonState()`: optionally expose current enabled state in JSON state response

5. **README.md structure**
   - Overview of the usermod
   - Table of all config parameters with: key name, type, default value, valid range, description
   - Grouped by category: Trigger Inputs, LDR Sensor, Timing, Brightness

## Risks / Trade-offs

- **[Directory rename breaks existing configs]** If a user upgrades with an existing cfg.json, the config key `"StairLightPi"` in JSON is unchanged (it was always the display name) — no breakage
- **[Pin dropdown portability]** ESP32 and ESP8266 have different valid GPIO ranges → Use `#ifdef` to generate platform-appropriate option lists; the dropdown will only show valid pins for the target
- **[AppendConfigData override conflict]** The existing usermod does not implement `appendConfigData()`, so adding it is a pure addition with no override conflict
- **[readFromJsonState not currently implemented]** Adding it is also a pure addition — no existing method to conflict with
