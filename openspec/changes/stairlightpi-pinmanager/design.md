## Context

StairLightPi uses three pins: `_topTriggerPin` (input), `_bottomTriggerPin` (input), and `_ldrPin` (analog input). It currently calls `pinMode()` directly without any pin registration. The WLED `PinManager` system tracks pin ownership via `allocatePin()`/`deallocatePin()`, which feeds the `/json/pins` endpoint used by `makePinSelect()` in the UI. Without registration, `makePinSelect()` cannot know which pins StairLightPi uses.

The reference implementation is `LDR_Dusk_Dawn_v2`, which uses:
- `PinManager::allocatePin(pin, false, PinOwner::UM_LDR_DUSK_DAWN)` in `setup()`
- `PinManager::deallocatePin(oldPin, PinOwner::UM_LDR_DUSK_DAWN)` + re-setup in `readFromConfig()` when pin changes

## Goals / Non-Goals

**Goals:**
- Register `_topTriggerPin`, `_bottomTriggerPin`, `_ldrPin` with `PinManager` on startup
- Deallocate old pins and allocate new ones when pin config changes
- Disable affected features when allocation fails (occupied pins)

**Non-Goals:**
- No changes to existing pin dropdown rendering (already uses `makePinSelect()`)
- No changes to the `PinManager` API or other usermods
- No behavioral changes to the state machine

## Decisions

| Decision | Rationale | Alternatives Considered |
|----------|-----------|------------------------|
| `allocatePin(pin, false, tag)` for all three pins | All three are input pins (trigger = digital input, LDR = analog input). `false` = input mode. | `allocatePin(pin, true, tag)` for output (wrong — these are inputs) |
| Disable usermod on critical allocation failure | If a trigger or LDR pin is occupied, partial operation is error-prone. Matches `LDR_Dusk_Dawn_v2` behavior. | Continue with invalid pin (silent failure, no pin read) |
| Pin change detection in `readFromConfig` | Same approach as `LDR_Dusk_Dawn_v2`: save old pin value before `getJsonValue`, compare after, deallocate old + allocate new if changed. | Always deallocate/allocate (wasteful), always call `setup()` (unnecessary) |
| Wrap allocation failure with `enabled = false` | The usermod already has an `enabled` flag used for toggling. Disabling on allocation failure is consistent. | Only for individual features (over-engineered for current use) |

## Risks / Trade-offs

- **[Init ordering]** `setup()` is called once at boot. If a pin is occupied at boot, the usermod disables itself and never tries again until reboot. → Acceptable; user must fix config and reboot.
- **[readFromConfig ordering]** `readFromConfig` is called after `setup()`. The `initDone` flag (like `LDR_Dusk_Dawn_v2`) prevents deallocation on first load before `setup()` allocated anything. → Implement `initDone` flag.
- **[LDR pin ADC validation]** `LDR_Dusk_Dawn_v2` checks `digitalPinToAnalogChannel(pin) >= 0` for the LDR pin. StairLightPi does not validate this yet. → Optional improvement, not in scope.