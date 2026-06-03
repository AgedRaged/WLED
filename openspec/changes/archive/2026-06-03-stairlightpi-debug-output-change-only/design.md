## Context

The StairLightPi debug output currently prints a loop summary on every iteration (~50 Hz) and LDR values every ~1 s regardless of whether anything changed. On a live system this floods the serial console (thousands of lines per minute) making it impossible to spot actual state transitions.

## Goals / Non-Goals

**Goals:**
- Loop summary prints only when any of `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, `_bottomTriggerFired` changes
- LDR prints only when `_isDark` or `_isStable` transitions (threshold crossing, stability gained/lost)
- State machine transition prints remain (already change-based per-state)
- Trigger raw-changed and fired prints remain (already change-based)

**Non-Goals:**
- No changes to trigger or state machine debug output
- No behavior or logic changes to the usermod
- No changes outside `#ifdef WLED_DEBUG` blocks

## Decisions

1. **Separate tracking variables for loop summary** — `_debugPrevState` is already used by processStateMachine() for transition prints. Adding separate `_debugLoopPrev*` variables avoids interference between the two change-detection scopes.

2. **Remove `_ldrDebugTimer` entirely** — the periodic throttle is replaced by change detection comparing `_isDark`/`_isStable` against previous values.

## Risks / Trade-offs

- **[First-print suppression]** If a variable starts at the tracking default (e.g., `_debugLoopPrevDark = false` and `_isDark` is also `false`), the initial state won't print until the first actual change. This is acceptable — the initial state is visible via the state machine `ST_INIT → ST_IDLE` transition print.
