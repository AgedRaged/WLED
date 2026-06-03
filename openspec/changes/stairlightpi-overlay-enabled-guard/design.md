## Context

The StairLightPi usermod has an `enabled` boolean (from `addToConfig()` / `readFromConfig()`) that toggles the usermod on/off. The `loop()` method correctly checks `if (!enabled) return;`, but `handleOverlayDraw()` does not — it unconditionally writes step pixel colors on every frame, overwriting WLED effects even when the usermod is disabled.

The call chain:
```
strip.show() callback → handleOverlayDraw() (overlay.cpp)
  → UsermodManager::handleOverlayDraw()
    → StairLightPi::handleOverlayDraw()  ← MISSING enabled check
      → strip.setPixelColor(i, color) for all _numSteps
```

## Goals / Non-Goals

**Goals:**
- When `enabled == false`, `handleOverlayDraw()` shall not write any pixels
- When `enabled == true && idle`, `handleOverlayDraw()` continues writing `makeColor(0)` (black) to step pixels (existing behavior unchanged)

**Non-Goals:**
- No changes to idle behavior (black vs pass-through — covered by separate change)
- No config, API, or JSON state changes
- No changes to `loop()` or other methods

## Decisions

| Decision | Rationale |
|----------|-----------|
| Single `if (!enabled) return;` guard | Minimal, safe, matches pattern already used in `loop()`. One line. No side effects. |
| No additional state tracking | `enabled` is already the single source of truth. No need for `_overlayEnabled` flag. |

## Risks / Trade-offs

- **Risk**: Race condition if `enabled` changes during frame render → `loop()` sees new value, `handleOverlayDraw()` sees old. **Mitigation**: atomic 1-byte read/write on bool on single-core ESP; worst case one extra frame of overlay. Acceptable.
