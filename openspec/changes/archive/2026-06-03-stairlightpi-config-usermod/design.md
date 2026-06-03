## Context

The StairLightPi usermod (`usermods/StairLightPi/usermod_StairLightPi.h`) has a fully functional state machine with config persistence via `addToConfig()`/`readFromConfig()`. However, `processFades()` uses a hardcoded `fadeDuration = 300` for all brightness transitions (both increasing and decreasing). The `enabled` flag is only in JSON state (`addToJsonState`/`readFromJsonState`) and is absent from `addToConfig()`, meaning it resets on reboot.

The WLED Usermod Config system auto-generates form fields from `addToConfig()` output: booleans → checkboxes, numbers → number inputs. No `appendConfigData()` changes are needed for basic fields.

## Goals / Non-Goals

**Goals:**
- Add `_fadeUpTime` (uint16_t, ms) and `_fadeDownTime` (uint16_t, ms) as configurable member variables
- Replace hardcoded `300` in `processFades()` with conditional use of `_fadeUpTime` (increasing brightness) and `_fadeDownTime` (decreasing brightness)
- Add `enabled` (bool) to `addToConfig()` so it persists in cfg.json and renders as a checkbox in Usermod Config
- Keep `addToJsonState()`/`readFromJsonState()` for Info tab toggle (redundant but harmless — both config and state paths will work)

**Non-Goals:**
- No changes to the state machine logic or other timing parameters
- No changes to pin dropdowns or `appendConfigData()` (already done by prior change)
- No changes to the Info tab toggle or JSON state handling
- No changes to usermod ID, class name, or file structure

## Decisions

1. **Separate up/down fade times vs single time**
   - Many stair controllers use symmetric fade (same speed both directions). However, the user specifically requested separate `FadeUpTime` and `FadeDownTime`. Default both to 300ms to match current behavior.
   - `_fadeUpTime` is used when `_fadeTarget[s] > _fadeBrightness[s]` (brightness increasing)
   - `_fadeDownTime` is used when `_fadeTarget[s] < _fadeBrightness[s]` (brightness decreasing)

2. **Config key naming: `FadeUpTime` / `FadeDownTime`**
   - Matches existing config key style in the usermod (PascalCase: `TopTriggerPin`, `ReversePauseTimeMS`, etc.)
   - Avoids breaking existing configs (new keys have defaults)

3. **`enabled` persistence approach**
   - Add to `addToConfig()` as `top[FPSTR(_enabled)] = enabled;` — same as audioreactive
   - The existing `addToJsonState()`/`readFromJsonState()` remain for real-time toggling from Info tab
   - On boot, `readFromConfig()` will restore the persisted value; runtime toggles hit both config and state paths

4. **No UI changes needed**
   - Auto-generated fields from `addToConfig()` produce a checkbox for `enabled` (bool) and number inputs for `FadeUpTime`/`FadeDownTime` (uint16_t)
   - No `appendConfigData()` override needed for basic numeric/boolean fields
   - No changes to `settings_um.htm` or any web UI files

## Risks / Trade-offs

- **[Dual enabled paths]** The `enabled` flag is now both in config (persisted) and JSON state (real-time). The config path loads on boot; the state path handles runtime toggles. Both write to the same variable, so they won't conflict if the user saves config after toggling via Info tab. Minor risk: if `readFromConfig()` is called at runtime (not just boot), it could overwrite a recent Info tab toggle. WLED typically only calls `readFromConfig()` on boot/config save, so this is acceptable.
- **[Default values match current behavior]** `_fadeUpTime = 300`, `_fadeDownTime = 300`, `enabled = true` — existing users upgrading will see no behavioral change.
- **[Range validation]** No min/max enforcement on fade times. Very small values (<10ms) may cause flickering; very large values (>60000ms) may cause unexpected delays. Users are expected to enter reasonable values. Future enhancement could add clamping.
