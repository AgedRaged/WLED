## Why

When StairLightPi usermod is disabled via the enabled/disabled toggle, its `handleOverlayDraw()` still writes to step pixels every frame, overwriting whatever WLED effects set. The user cannot use WLED effects on stair pixels while the usermod is installed, even when disabled.

## What Changes

- Add `if (!enabled) return;` guard at the top of `handleOverlayDraw()` so the usermod stops writing pixels when disabled
- When enabled and idle, the usermod continues to write black (`makeColor(0)`) to step pixels (no behavior change in enabled state)

## Capabilities

### New Capabilities

*None. This is a bugfix with no new capabilities.*

### Modified Capabilities

*None. No spec-level requirement changes.*

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h` — one line added to `handleOverlayDraw()`
- No API changes, no config changes, no JSON state changes
