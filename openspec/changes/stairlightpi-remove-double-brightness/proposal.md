## Why

The StairLightPi usermod applies master brightness twice: once in its own `scaleBrightness()` (called from `makeColor()`) and once by the bus layer in `show()` (`color_fade()` in `BusDigital::setPixelColor()`). This produces an effective brightness of `_fadeBrightness * (masterBri/255)²` instead of the intended `_fadeBrightness * masterBri/255`. At default brightness (127), the stairs appear at ~25% of the configured level instead of ~50%.

## What Changes

- Remove call to `scaleBrightness()` from `makeColor()` — the usermod's `_fadeBrightness[s]` value is passed directly as the pixel color, consistent with all other WLED effects and overlays
- This is **not** a breaking change: master brightness still affects output, but now correctly (single application, matching all other effects)

## Capabilities

### New Capabilities

*None.*

### Modified Capabilities

*None.*

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h` — `makeColor()` no longer calls `scaleBrightness()`; `scaleBrightness()` method can be removed
- Output brightness at default master brightness (127) will approximately double (fixing the current ~50% reduction)
- Master brightness control remains consistent with all other WLED output
