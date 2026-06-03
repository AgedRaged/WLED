## Why

The StairLightPi usermod uses linear fades for all brightness transitions. Due to the Weber-Fechner law (logarithmic human perception), the off→dim and dim→off transitions (0↔8) feel jerky: the final step 1→0 is a 100% perceptual change. Increasing `_fadeDownTimeMs` to 1200ms fixes the dim→off but makes the bright→dim transition (128→8) feel too slow.

## What Changes

- Add new config parameter `FadeOffTimeMs` (`_fadeOffTimeMs`, default 800ms) for transitions involving `_lightOffLevel` (0)
- Replace linear interpolation in `processFades()` with `smoothstep(t) = t²(3-2t)` ease-in-out for all fades
- Update README with new parameter documentation

## Capabilities

### New Capabilities

*None. No new capabilities — this is a refinement of existing fade behavior.*

### Modified Capabilities

*None.*

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h` — new member `_fadeOffTimeMs`, config serialization, smoothstep in `processFades()`, duration selection logic
- `usermods/StairLightPi/README.md` — add `FadeOffTimeMs` row to Timing table
