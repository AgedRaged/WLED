## Context

The brightness pipeline in WLED `show()` applies master brightness exactly once per pixel, in `BusDigital::setPixelColor()` via `color_fade(c, _bri, true)` (bus_manager.cpp:276). All WLED effects write raw pixel values and rely on this single application.

The StairLightPi usermod's `makeColor()` calls `scaleBrightness()` which pre-multiplies by `strip.getBrightness() / 255`. The result then gets multiplied again by the bus layer — producing an unintended quadratic brightness curve: `_fadeBrightness * (masterBri/255)²`.

## Goals / Non-Goals

**Goals:**
- `makeColor()` shall pass the fade brightness value directly without pre-scaling by master brightness
- Master brightness shall still affect stair output, now with correct single-application scaling (matching all other effects)

**Non-Goals:**
- No changes to master brightness handling in WLED core
- No new config parameters
- No changes to state machine, triggers, or animation logic

## Decisions

| Decision | Rationale |
|----------|-----------|
| Remove `scaleBrightness()` call from `makeColor()` | Minimum change. The bus layer handles brightness uniformly for all pixels. |
| Keep `scaleBrightness()` method (don't delete) | It may be useful elsewhere; removing the call is sufficient. Alternatively, remove as dead code. |

## Risks / Trade-offs

- **Risk**: Users who compensated for the dim output by raising master brightness or `_ambientLightLevel`/`_fullOnLevel` will see ~2x brighter stairs after this fix. **Mitigation**: This is a bugfix, not a behavior change — the correct behavior is the intended one. Users can lower their configured values.
- **Risk**: If master brightness is used as a "stairs off" mechanism, this still works (masterBri=0 → stairs off). Same behavior as before.
