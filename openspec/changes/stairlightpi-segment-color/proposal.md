## Why

The StairLightPi animation currently uses a hardcoded warm-white channel (RGBW32(0,0,0,brightness)). Users have no way to change the animation color without modifying firmware. Using the primary color from WLED's built-in color wheel (segment(0).col[0]) gives intuitive, zero-config color control.

## What Changes

- Replace hardcoded warm-white in `makeColor()` with `segment(0).col[0]` primary color
- Remove the hardcoded `RGBW32(0,0,0,brightness)` call
- No new config fields, no UI changes, no breaking changes

## Capabilities

### New Capabilities
- `stairlightpi-animation-color`: The StairLightPi usermod uses the WLED segment 0 primary color (from the color wheel) for its stair animation, instead of hardcoded warm white.

### Modified Capabilities
- (none)

## Impact

- Single function change in `usermod_StairLightPi.h`: `makeColor()`
- No API, config, or UI changes
- No breaking changes — existing presets continue to work, animation simply adopts whatever color is set in segment 0
