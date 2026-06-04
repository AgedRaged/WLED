## Context

`makeColor()` in `usermod_StairLightPi.h` currently returns `RGBW32(0,0,0,brightness)` — hardcoded warm-white W channel. The usermod's `handleOverlayDraw()` calls `makeColor(_fadeBrightness[s])` for each step. WLED's `Segment` stores three primary colors (`col[0]`, `col[1]`, `col[2]`) as 32-bit RGBW values, settable via the UI color wheel.

## Goals / Non-Goals

**Goals:**
- Animation color follows segment 0's primary color (`col[0]`)
- No new config fields or UI elements
- Backward compatible — presets and existing configs work unchanged

**Non-Goals:**
- No per-step or per-trigger color differentiation
- No palette support (no colorFromPalette)
- No UI toggle between "use segment color" vs "use config color"

## Decisions

1. **Use `segment(0).col[0]` instead of hardcoded white**
   - Why: Zero config — user already knows the color wheel. No breaking change.
   - Alternative considered: Config R/G/B sliders — adds UI clutter, duplicates WLED's own color picker.
   - Alternative considered: `col[1]` or `col[2]` — users expect primary color (`col[0]`) as default.

2. **Apply gamma correction only when `gammaCorrectCol` is true**
   - Keep the existing `gamma32inv(col)` guard to match WLED conventions.

3. **Scale brightness with `scaleBrightness()`**
   - Keep existing per-pixel `brightness` parameter, multiply with current segment color.

## Risks / Trade-offs

- If segment 0 has no color set (fresh WLED install, col[0]=0), animation will be black.
  → Mitigation: user naturally sets a color when using WLED. This is edge-case at first boot.
- If segment 0 is deleted, `strip.getSegment(0)` may return invalid data.
  → Mitigation: guard with segment count check, fall back to warm-white if segment 0 unavailable.
