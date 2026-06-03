## Why

When `TopTriggerActiveLevel` or `BottomTriggerActiveLevel` is set to `1` (HIGH = active), the trigger pin is configured as plain `INPUT` with no pull resistor. A floating/unconnected pin picks up electrical noise, toggling between 0 and 1 rapidly. The debounce timer repeatedly resets, then whenever noise briefly stabilizes for the debounce period, a false trigger fires. This makes the usermod unusable with active-high sensors unless the sensor constantly drives the pin.

## What Changes

- Trigger pin setup in `setup()`: use `INPUT_PULLDOWN` when `triggerActiveLevel == 1` instead of plain `INPUT`
- Trigger pin setup: use `INPUT_PULLUP` when `triggerActiveLevel == 0` (already the case, no change needed)
- This ensures trigger pins are never left floating regardless of active level configuration

## Capabilities

### New Capabilities

- `trigger-pull-config`: Always enable internal pull resistor on trigger pins — PULLUP for active-low, PULLDOWN for active-high — to prevent floating-pin noise and phantom triggers

### Modified Capabilities

*(none — no existing specs are being modified)*

## Impact

- **File**: `usermods/StairLightPi/usermod_StairLightPi.h` — two lines in `setup()` method (trigger pin `pinMode` calls)
- **Behavior**: With active-high (`triggerActiveLevel = 1`), the pin now uses internal pulldown instead of floating input. This means:
  - A floating pin defaults LOW (inactive) instead of toggling randomly
  - Active-high sensors that drive the pin HIGH will still trigger correctly
  - **Limitation**: ESP32 GPIOs 34–39 are input-only and have no pull resistors — these should not be used as trigger pins (a note in config description is sufficient)
- **No breaking changes**: All existing configurations continue to work; users with active-high sensors just get a stable inactive default when the sensor isn't driving the pin
