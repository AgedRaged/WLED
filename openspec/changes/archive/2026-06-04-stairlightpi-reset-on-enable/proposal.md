## Why

When the StairLightPi usermod is disabled during an active animation (e.g., during upwards or downwards stepping) and later re-enabled, the animation resumes from its last position instead of restarting from the beginning. This behavior can be confusing for users who expect a clean restart when re-enabling the usermod.

## What Changes

- Add state reset logic when the StairLightPi usermod transitions from disabled to enabled state
- Reset all state machine variables (_state, _currentStep, fade arrays, timers) to initial conditions
- Ensure animation restarts cleanly from the waiting-for-trigger state upon re-enablement

## Capabilities

### New Capabilities
- `stairlightpi-reset-on-enable`: The StairLightPi usermod resets its internal state machine to initial conditions when transitioning from disabled to enabled, ensuring animations restart cleanly rather than resuming from previous position.

### Modified Capabilities
- (none)

## Impact

- Modified function: `readFromConfig()` in `usermod_StairLightPi.h`
- Added member variable: `_wasEnabled` to track previous enable state
- No changes to WLED core, config structure, or other usermods
- Backward compatible - existing configurations and presets work unchanged