## Context

The StairLightPi config UI currently uses `addDropdown()`/`addOption()` in `appendConfigData()` to build pin selectors for `TopTriggerPin`, `BottomTriggerPin`, and `LdrPin`. This approach:
- Lists all GPIO pins regardless of occupancy
- Does not show which pins are already in use by other usermods
- Requires maintaining separate pin lists for ESP32 and ESP8266
- Has a custom `validateConfig` JS function that only checks conflicts between the three StairLightPi pins

WLED's `common.js` provides `makePinSelect(name, flags)` which:
- Queries `/json/pins` for live pin occupancy
- Greys out (`disabled=true`) pins in use by other components
- Shows the owner name in parentheses (e.g., `"12 (Audioreactive)"`)
- Respects `d.rsvd` (reserved pins), `d.ro_gpio` (read-only GPIOs), and capability flags

## Goals / Non-Goals

**Goals:**
- Replace manual pin dropdown generation with `makePinSelect()` calls for all three pin fields
- Remove the `esp32Pins[]`/`esp8266Pins[]` pin list constants
- Simplify or remove the `validateConfig` function (pin conflicts are handled natively by `makePinSelect`)

**Non-Goals:**
- No changes to pin storage, config serialization, or firmware logic
- No changes to other usermods
- No changes to how `-1 (unused)` is handled (it's already the first option in `makePinSelect`)

## Decisions

| Decision | Rationale | Alternatives Considered |
|----------|-----------|------------------------|
| Add `flags=1` (output) for LdrPin | The LDR pin is an analog input, not an output. Use `flags=4` (ADC) instead. | `flags=0` (no filter) — would show all pins including outputs, less helpful |
| Add `flags=0` for trigger pins | Trigger pins can be any GPIO with pullup/pulldown — no capability filter needed. | `flags=2` (touch) — too restrictive; PIR sensors work on any GPIO |
| Keep `validateConfig` but simplify | Framework may call it; keep the function but make it a no-op returning `true`. | Remove entirely (risks breaking framework expectations), keep complex validation (redundant with makePinSelect) |
| No need for `addDropdown`/`addOption` after migration | `makePinSelect` handles the full lifecycle. | Keep both (confusing, dual code paths) |

## Risks / Trade-offs

- **[makePinSelect availability]** `makePinSelect()` is defined in `common.js` which is loaded on all config pages. No risk.
- **[makePinSelect timing]** `makePinSelect` expects the `<input>` element to already exist in the DOM. The config framework creates fields before running `appendConfigData` JS, so timing is safe.
- **[Flags mismatch]** If trigger pins need different capabilities in the future, `makePinSelect` flags can be adjusted without changing the call pattern.