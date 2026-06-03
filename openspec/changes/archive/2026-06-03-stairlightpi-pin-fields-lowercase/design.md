## Context

The Usermod Setup page (`settings_um.htm`) auto-detects GPIO pin fields by checking `i.name.includes("pin")` (lowercase) and `f.substr(-3)==="pin"` (lowercase). StairLightPi uses `TopTriggerPin`, `BottomTriggerPin`, `LdrPin` with capital "P". The `appendConfigData()` previously emitted `makePinSelect()` calls with the wrong name format (`Trigger_TopTriggerPin` instead of the colon-delimited format `StairLightPi:Trigger:TopTriggerpin`), so they never executed successfully.

The fix is to align with the convention used by AudioReactive and other usermods: lowercase "pin" suffix in config keys. This enables the built-in auto-detection in `settings_um.htm` without any custom JS.

## Goals / Non-Goals

**Goals:**
- Rename config keys `TopTriggerPin`→`TopTriggerpin`, `BottomTriggerPin`→`BottomTriggerpin`, `LdrPin`→`Ldrpin` in `addToConfig()` and `readFromConfig()`
- Remove broken `makePinSelect()` calls from `appendConfigData()`
- Update README documentation

**Non-Goals:**
- No changes to C++ member variable names (they already use `_pin` suffix)
- No changes to the framework (`settings_um.htm`)
- No behavioral changes to the state machine

## Decisions

| Decision | Rationale | Alternatives Considered |
|----------|-----------|------------------------|
| Rename config keys (breaking) | The auto-detection in `settings_um.htm` requires lowercase "pin". This aligns with AudioReactive's convention. | Fix `settings_um.htm` to also match "Pin" (modifies framework, affects all usermods), emit custom JS in `appendConfigData` (fragile, already failed) |
| Remove `makePinSelect()` calls | The calls used incorrect name format (`Trigger_TopTriggerPin` vs `StairLightPi:Trigger:TopTriggerpin`). After the rename, auto-detection handles everything. | Fix the name format (auto-detection makes this redundant) |

## Risks / Trade-offs

- **[Config loss]** Existing saved configs with old keys will silently default to (22, 23, 34). → Mitigation: one-time rename, defaults are reasonable
- **[README accuracy]** The README table documents the old key names. → Mitigation: update README