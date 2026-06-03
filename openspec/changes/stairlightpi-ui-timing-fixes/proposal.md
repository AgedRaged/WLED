## Why

The StairLightPi usermod has two issues: (1) the settings UI in the Usermod Setup page has poor information architecture with the Enabled checkbox buried at the bottom among all other fields, making it hard to find, and (2) the `PauseBetweenTwoStepsMS` delay is incorrectly applied before the first segment fade after a trigger, preventing immediate response and blocking the wavy overlap effect when `PauseBetweenTwoStepsMS < FadeUpTime`.

## What Changes

- Move Enabled checkbox to the top of the StairLightPi settings, followed by a horizontal divider
- Group remaining config fields logically (trigger, LDR, timing, brightness) with horizontal dividers between groups
- Fix state machine so the first segment starts fading immediately on trigger, without the `PauseBetweenTwoStepsMS` delay
- Remove implicit constraint that `PauseBetweenTwoStepsMS >= FadeUpTime` by fixing the first-step delay, enabling wavy overlapping fade transitions
- Update `appendConfigData()` to match the new grouped field naming

## Capabilities

### New Capabilities
- `settings-ui-layout`: Restructured configuration UI for the StairLightPi usermod with logical grouping and dividers
- `wavy-transition-support`: Allow `PauseBetweenTwoStepsMS < FadeUpTime` for overlapping wavy fade transitions with immediate first-step trigger response

### Modified Capabilities

None — no existing specs are affected.

## Impact

- `usermods/StairLightPi/usermod_StairLightPi.h`: Core changes to `addToConfig()`, `readFromConfig()`, `appendConfigData()`, and the state machine `processStateMachine()` method
- JSON config structure changes: fields are now nested under group keys (e.g., `Trigger`, `LDR Sensor`, `Timing`, `Brightness`), requiring users to re-save their settings after update
- No API, dependency, or build system changes
