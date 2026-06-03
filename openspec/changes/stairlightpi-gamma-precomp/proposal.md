## Why

When WLED's gamma correction (`gammaCorrectCol`) is enabled, the `show()` pipeline applies `gamma32()` to every non-zero pixel — including those written by StairLightPi's `handleOverlayDraw()`. The usermod writes raw brightness values without pre-compensation, so low ambient/fade levels (e.g., 5/255) get crushed to 0 by the gamma curve. The LEDs appear fully off instead of dimly lit.

## What Changes

- Apply `gamma32inv()` pre-compensation in `makeColor()` or `handleOverlayDraw()`, conditional on `gammaCorrectCol`, so that after `gamma32()` is applied in `show()`, the intended brightness is preserved
- No changes to the pixel data format, segment system, or JSON API

## Capabilities

### New Capabilities

*None. This is a bugfix with no new capabilities.*

### Modified Capabilities

*None. No spec-level requirement changes.*

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h` — one conditional pre-compensation line in `makeColor()` or `handleOverlayDraw()`
- No API, config, or JSON state changes
