## Context

The StairLightPi usermod writes pixel colors via `handleOverlayDraw()` → `writeStepPixels()` → `strip.setPixelColor()`. These raw values go into the `_pixels[]` buffer. Later, `WS2812FX::show()` applies `gamma32(c)` to every non-zero pixel before sending to the bus (FX_fcn.cpp:1725-1727).

WLED's built-in effects pre-compensate for this by applying `gamma8inv()` or `gamma32inv()` before writing (e.g., FX_fcn.cpp:1404). The StairLightPi usermod does not, so low brightness values (ambient light levels, fade tails) get crushed to 0 by the gamma curve.

## Goals / Non-Goals

**Goals:**
- When `gammaCorrectCol == true`, pre-compensate pixel colors with `gamma32inv()` so intended brightness survives `gamma32()` in `show()`
- When `gammaCorrectCol == false`, no behavior change

**Non-Goals:**
- No changes to the segment system, JSON API, or config
- No changes to `_fadeBrightness` or other state variables

## Decisions

| Decision | Rationale |
|----------|-----------|
| Pre-compensate in `handleOverlayDraw()` (not `makeColor()`) | `writeAllPixels()` and `writeRangePixels()` also write raw colors; centralizing in `handleOverlayDraw()` is the safest scope. Alternatively, pre-comp in `makeColor()` if we verify all callers benefit. |
| Conditional on `gammaCorrectCol` | Matches WLED's own pattern (`if (gammaCorrectCol) ... = gamma8inv(...)`). Ensures no double-application when gamma is off. |

## Risks / Trade-offs

- **Risk**: Double-application if `show()` logic changes. **Mitigation**: Tied to `gammaCorrectCol` — same guard used by all WLED effects. Low risk.
- **Risk**: `gamma32inv()` of zero is zero, so no impact on fully-off pixels. Safe.
