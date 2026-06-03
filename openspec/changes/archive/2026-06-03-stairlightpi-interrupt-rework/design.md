## Context

The StairLightPi usermod has two interrupt enable flags that incorrectly gate trigger detection in `updateTriggers()` (`usermod_StairLightPi.h:219-226, 242-248`). When disabled (`false`), the trigger never fires, making the entire animation unusable. The intended semantic is that trigger pins can be disabled by setting them to `-1` (unused), and the interrupt flags should control what happens *during* an active animation.

## Goals / Non-Goals

**Goals:**
- Support `-1` (unused) for `TopTriggerPin` and `BottomTriggerPin` — skip `pinMode()` and `digitalRead()` when pin is `-1`
- Remove interrupt enable guards from `updateTriggers()` — triggers always fire when pin >= 0
- Replace direction-reversal on interrupt with all-lit timer extension: when a trigger fires during the all-lit phase and the corresponding interrupt enable is true, reset `_allLitTime = now`
- After `_interruptCount >= _maxInterruptSeries`, transition to `ST_IDLE` instead of `ST_TRANSITION`
- Add `-1` (unused) as the first option in pin dropdowns and mark occupied pins as disabled

**Non-Goals:**
- No changes to LDR sensor, fade logic, `ST_INIT`, `ST_IDLE`, `ST_DARK`, or `ST_TRANSITION` states
- No new configuration parameters
- No changes to `handleOverlayDraw()` or pixel output

## Decisions

### Decision 1: Remove interrupt enable from trigger detection entirely

**Current**: `_upwardsInterruptEnable` guards `_topTriggerFired = true`, `_downwardsInterruptEnable` guards `_bottomTriggerFired = true`.

**New**: Remove both guards from `updateTriggers()`. Pin `-1` provides the disable mechanism. The interrupt enable flags are moved to the state machine where they decide whether a trigger extends the all-lit timer.

### Decision 2: Extend not reverse in the all-lit phase

**Current**: During the all-lit phase, `_bottomTriggerFired` reverses to `ST_DOWNWARDS`, `_topTriggerFired` reverses to `ST_UPWARDS`. After `_maxInterruptSeries` reversals, go to `ST_TRANSITION`.

**New**: During the all-lit phase, `_bottomTriggerFired && _downwardsInterruptEnable` resets `_allLitTime = now` (extend). Same for `_topTriggerFired && _upwardsInterruptEnable`. After `_maxInterruptSeries` extensions, go to `ST_IDLE`. Direction reversal is removed.

### Decision 3: Total interrupt count resets on new trigger sequence

The `_interruptCount` is reset to 0 when entering `ST_UPWARDS` or `ST_DOWNWARDS` from `ST_DARK` (a fresh trigger sequence). During the all-lit extension phase, each extension increments the counter. After `_maxInterruptSeries`, the next extension sends the system to `ST_IDLE` instead. This means `MaxInterruptSeries` controls how many times motion can re-trigger the lights before they finally turn off.

### Decision 4: Pin -1 support with pin occupancy

Adding `-1` as the first dropdown option with label `"unused"` allows users to disable individual trigger pins. The WLED settings page's `addDD()` function (`settings_um.htm`) automatically disables already-occupied pins in the dropdown, preventing conflicts.

## Risks / Trade-offs

- **Breaking change**: Users who set `UpwardsInterruptEnable = false` expecting triggers to be disabled must now set the pin to `-1` instead. Mitigated by README update.
- **Behavior change**: Direction reversal on interrupt is removed. Users relying on the reversal behavior need an alternative approach. This is intentional per the new design.
