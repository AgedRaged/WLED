## Why

The StairLightPi usermod has inconsistent config field naming: `FadeUpTime` and `FadeDownTime` lack the `Ms` unit suffix that all other time-based fields use (`PauseBetweenTwoStepsMS`, `ReversePauseTimeMS`, `TopDebounceMs`, `BottomDebounceMs`). Additionally, the README descriptions for `UpwardsInterruptEnable` and `DownwardsInterruptEnable` are too terse to understand their actual behavior.

## What Changes

- **BREAKING**: Rename JSON config key `FadeUpTime` → `FadeUpTimeMs` and member variable `_fadeUpTime` → `_fadeUpTimeMs`
- **BREAKING**: Rename JSON config key `FadeDownTime` → `FadeDownTimeMs` and member variable `_fadeDownTime` → `_fadeDownTimeMs`
- Update README.md to reflect renamed fields
- Expand README.md descriptions for `UpwardsInterruptEnable` and `DownwardsInterruptEnable` to explain what happens when a trigger fires during an active upward/downward lighting sequence

## Capabilities

### New Capabilities
- `config-naming-consistency`: Standardize all time-based config fields to use `Ms` suffix
- `readme-documentation`: Clear documentation of interrupt enable behavior

### Modified Capabilities

None.

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h`: Rename `FadeUpTime`→`FadeUpTimeMs`, `FadeDownTime`→`FadeDownTimeMs` in JSON config (addToConfig/readFromConfig) and member variables
- `usermods/StairLightPi/README.md`: Update field names and expand interrupt descriptions
- **Breaking**: Users must re-save config after update (existing saved `FadeUpTime`/`FadeDownTime` values will not migrate automatically)
