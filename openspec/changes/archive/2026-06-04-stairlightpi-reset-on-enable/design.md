## Context

The StairLightPi usermod implements a state machine for controlling LED stair animations based on PIR triggers and LDR ambient light sensing. The state machine tracks:
- Current state (_state: ST_INIT, ST_IDLE, ST_DARK, ST_UPWARDS, ST_DOWNWARDS, ST_TRANSITION)
- Current step (_currentStep)
- Fade timers and values for each step (_fadeStart[], _fadeFrom[], _fadeTarget[], _fadeBrightness[])
- All-lit timer (_allLitTime)
- Interrupt counter (_interruptCount)

When the usermod is disabled (`enabled = false`), the `loop()` method returns early, preserving all state machine variables. The enable/disable toggle happens primarily through `readFromJsonState()` (WLED JSON API → UI button in info panel), not `readFromConfig()`. Upon re-enablement (`enabled = true`), the state machine continues from exactly where it left off.

Current `ST_INIT` handler is also incomplete: it resets fade arrays and `_interruptCount`, but leaves `_currentStep`, `_stepStartTime`, `_allLitTime`, `_topTriggerFired`, and `_bottomTriggerFired` stale. This can cause immediate false triggers after a reset.

## Goals / Non-Goals

**Goals:**
- Reset StairLightPi state machine to initial conditions when transitioning from disabled to enabled
- Ensure animation restarts cleanly from waiting-for-trigger state upon re-enablement
- Maintain backward compatibility with existing configurations and presets
- Keep implementation minimal and focused

**Non-Goals:**
- Change the core state machine logic or animation behavior
- Add new configuration options for reset behavior
- Alter how the usermod functions when continuously enabled
- Affect other usermods or WLED core functionality

## Decisions

1. **Reset on enable transition**
   - Why: Most intuitive behavior - users expecting a fresh start when re-enabling the usermod
   - Alternative considered: Reset only when explicitly configured via new option - adds unnecessary complexity
   - Alternative considered: Reset on every `loop()` iteration when enabled - would disrupt continuous animations

2. **State reset to ST_INIT conditions**
   - Why: Matches initial power-on state, ensuring clean restart
   - Alternative considered: Reset to ST_IDLE only - would not reset fade arrays and timers
   - Alternative considered: Reset to ST_DARK - assumes dark condition which may not be true

3. **Edge detection in loop()**
   - Why: Catches ALL enable transitions regardless of source (JSON API, config, preset, direct access). The UI toggle button goes through `readFromJsonState()`, not `readFromConfig()`, so detecting in `readFromConfig()` would miss the primary use case.
   - How: `loop()` sets `_wasEnabled = false` when disabled; on next entry with `enabled = true`, the `!_wasEnabled` edge triggers the reset.
   - Alternative considered: Detection in `readFromJsonState()` only - misses non-JSON enable paths (direct member access, presets)
   - Alternative considered: Detection in `readFromConfig()` only - misses the live toggle button entirely

4. **Separate `resetStateMachine()` method**
   - Why: Explicit, self-contained, no side effects on existing ST_INIT behavior. Sets `_state = ST_INIT` after comprehensive cleanup, so the state machine naturally flows through `ST_INIT → ST_IDLE → ST_DARK → [...]` on subsequent loop iterations.
   - Resets: fade arrays, `_interruptCount`, `_currentStep`, `_stepStartTime`, `_allLitTime`, `_topTriggerFired`, `_bottomTriggerFired`
   - Alternative considered: Enhanced ST_INIT handler to clear all variables - mixes boot+reset concerns, less explicit
   - Alternative considered: Inline reset in detection code - harder to read and maintain

5. **`_wasEnabled` initial value = true**
   - Why: Prevents false reset on first boot. On boot, `_state = ST_INIT` (from declaration) and `enabled = true` (default). Without this, the first `loop()` call would detect an edge and redundantly reset an already-clean state machine.
   - Alternative considered: Check `_initDone` in detection - adds unnecessary complexity
   - Alternative considered: Initialize to false and accept redundant first-boot reset - wastes cycles

## Risks / Trade-offs

- If usermod is disabled for config changes and re-enabled immediately, animation resets unexpectedly.
  → Mitigation: Users typically expect reset when re-enabling after intentional disable; brief config changes are rare edge case.
- Slight increase in memory usage (+1 byte for _wasEnabled flag).
  → Mitigation: Negligible impact on overall memory footprint.
- One redundant loop iteration after reset: `resetStateMachine()` does the work, then `processStateMachine()` runs ST_INIT which does similar work again.
  → Mitigation: Harmless. One extra 20ms iteration at reset time; fade arrays are already 0 so ST_INIT writes 0 on top of 0.