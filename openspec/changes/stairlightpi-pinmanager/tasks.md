## 1. PinOwner enum

- [x] 1.1 Add `UM_StairLightPi = USERMOD_ID_STAIRLIGHT_PI` to `PinOwner` enum in `pin_manager.h`
- [x] 2.1 Add `initDone` flag to member variables
- [x] 2.2 Guard `pinMode()` calls behind `PinManager::allocatePin()`: skip `pinMode` if allocation fails
- [x] 2.3 Set `initDone = true` at end of `setup()`
- [x] 3.1 Save old pin values before reading from JSON
- [x] 3.2 After reading, if `initDone` and pin changed: deallocate old pin, call `setup()` to allocate new pin
- [x] 3.3 Handle all three pins: `_topTriggerPin`, `_bottomTriggerPin`, `_ldrPin`