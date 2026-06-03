## Why

The StairLightPi config UI has `makePinSelect()` calls for its three pin fields, but the pin dropdowns do not grey out occupied pins. This is because StairLightPi never registers its pins with `PinManager::allocatePin()`. The `/json/pins` endpoint (which feeds `makePinSelect()`) has no record of StairLightPi pin usage, so all pins appear available.

## What Changes

- Add `PinOwner::UM_StairLightPi` to the `PinOwner` enum in `pin_manager.h`
- In `setup()`: call `PinManager::allocatePin()` for all three pins; disable features if allocation fails
- In `readFromConfig()`: detect pin changes, deallocate old pins, allocate new ones
- Disable the usermod (set `enabled = false`) if a critical pin cannot be allocated

## Capabilities

### New Capabilities
- `pinmanager-registration`: Register StairLightPi's trigger and LDR pins with `PinManager` so that `/json/pins` reflects their occupancy, causing `makePinSelect()` to grey them out in the UI.

### Modified Capabilities
*(none)*

## Impact

- **Files**: `wled00/pin_manager.h` (add `UM_StairLightPi`), `usermods/StairLightPi/usermod_StairLightPi.h` (add allocate/deallocate calls in setup + readFromConfig)
- **Behavior**: No functional change; pins now appear as occupied in the global pin registry, preventing conflicts with other usermods
