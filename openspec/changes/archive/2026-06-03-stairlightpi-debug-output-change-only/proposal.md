## Why

The debug output added in the previous change floods the serial console at ~50 Hz (loop summary every iteration) and ~1 Hz (LDR periodic print), making it impossible to spot actual state changes. Debug output should only appear when something meaningful changes.

## What Changes

- Loop summary (`[StairLightPi] loop: ...`): remove unconditional per-iteration print. Replace with change-detection — print only when `_state`, `enabled`, `_isDark`, `_isStable`, `_topTriggerFired`, or `_bottomTriggerFired` differs from the previous iteration
- LDR debug: remove the periodic ~1s throttle print. Keep the print on dark/stable transitions only
- Trigger raw-changed and fired prints: unchanged (already change-based)
- State machine transition prints: unchanged (already change-based)

## Capabilities

### New Capabilities
- `debug-output-change-only`: Change-detection-based debug output — all prints gated on state transitions rather than continuous polling

### Modified Capabilities
- `debug-output` (from `stairlightpi-usermod-debug-output`): the existing loop summary and LDR periodic prints are being replaced with change-detection-only variants

## Impact

- Only file changed: `usermods/StairLightPi/usermod_StairLightPi.h`
- No API, config, or behavior changes
- Zero impact in release builds (still behind `#ifdef WLED_DEBUG`)
