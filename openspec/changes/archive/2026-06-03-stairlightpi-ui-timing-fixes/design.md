## Context

The StairLightPi usermod (`usermods/StairLightPi/usermod_StairLightPi.h`) is a self-contained class that manages stair lighting using PIR triggers, an LDR sensor, and LED segments. All config is persisted via `addToConfig()` / `readFromConfig()` which generates the UI on the WLED Usermod Setup page (`settings_um.htm`).

The current `addToConfig()` outputs a flat JSON object with ~20 fields, `enabled` at the bottom. The settings page renders fields in JSON key order. There is no support for visual grouping — every field gets a `<br>` separator.

The state machine in `processStateMachine()` for states `ST_UPWARDS` and `ST_DOWNWARDS` applies `_pauseBetweenTwoStepsMS` to every step including the first, causing a delay between trigger and first segment illumination. Since `processFades()` runs independently per-step, overlapping fades are already possible in theory, but the first-step delay prevents an immediate start.

## Goals / Non-Goals

**Goals:**
- Move Enabled checkbox to the top of StairLightPi settings with an `<hr>` divider below it
- Group remaining fields into logical sections (Trigger, LDR Sensor, Timing, Brightness) separated by `<hr>` dividers
- First segment fades immediately on trigger (no `PauseBetweenTwoStepsMS` before step 0)
- Allow `PauseBetweenTwoStepsMS < FadeUpTime` to create overlapping wavy transitions
- Update pin dropdown helpers in `appendConfigData()` for new grouped field names
- Persisted config transparently migrates (no migration needed — config is re-saved on next save)

**Non-Goals:**
- No changes to the LDR sensor logic, trigger debounce, or interrupt handling
- No changes to `addToJsonInfo()`, `addToJsonState()`, or `readFromJsonState()` (the info panel and JSON API toggles remain untouched)
- No changes to `handleOverlayDraw()` or the per-step pixel writing
- No new configuration parameters are added

## Decisions

### Decision 1: Nested JSON objects for grouping (over appendConfigData DOM manipulation)

**Option A — Nested JSON in `addToConfig()`:** Restructure `addToConfig()` to output nested JSON objects for each group (Trigger, LDR Sensor, Timing, Brightness). The `addField()` function in `settings_um.htm` automatically adds `<hr class="sml">` and a group title `<p><u>GroupName</u></p>` when it encounters a nested object.

**Option B — DOM manipulation in `appendConfigData()`:** Keep flat JSON and use `appendConfigData()` to emit JS that moves elements and inserts `<hr>` DOM nodes after rendering.

**Chosen: Option A.** Nested JSON is cleaner, leverages existing `addField()` behavior for dividers, requires no JS hacks, and is the idiomatic WLED pattern for grouped usermod settings (several other usermods use this). The tradeoff is that `readFromConfig()` and `appendConfigData()` must be updated to match the new nesting, and existing saved configs won't match the new structure until re-saved.

### Decision 2: Fix first-step delay by immediately starting fade on state entry

In `ST_UPWARDS` and `ST_DOWNWARDS`, when `_currentStep < 0` (first entry), set `_currentStep` to the first/last step and call `fadeStep()` immediately without checking `_pauseBetweenTwoStepsMS`. Only subsequent steps check the pause. This ensures instant response on trigger while maintaining the inter-step delay.

## Risks / Trade-offs

- **Config structure change** → Users with saved StairLightPi settings will see default values after upgrade until they re-save. This is standard for WLED usermod config changes and users are accustomed to re-saving after updates.
- **Pin dropdown compatibility** → The `appendConfigData()` uses `addDropdown(ux, fieldName)` which constructs `um:fieldName` DOM lookups. With nesting, field names become `Group:FieldName`. The `addDropdown` function handles this correctly as long as the full prefixed name is passed — verified by reading `settings_um.htm`.
- **No migration path** → There is no versioning or migration for usermod configs. Users must re-save. This is acceptable for a single-usermod change in a community project.
