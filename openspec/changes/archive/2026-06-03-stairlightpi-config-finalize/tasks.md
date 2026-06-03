## 1. Rename Config Keys and Members

- [x] 1.1 Rename `_fadeOffTimeMs` → `_fadeAmbientOnOffTimeMs` (member declaration, `addToConfig()`, `readFromConfig()`, `processFades()`)
- [x] 1.2 Rename `_topDebounceMs` → `_topTriggerDebounceMs` (member declaration, `addToConfig()`, `readFromConfig()`, `updateTriggers()`)
- [x] 1.3 Rename `_bottomDebounceMs` → `_bottomTriggerDebounceMs` (member declaration, `addToConfig()`, `readFromConfig()`, `updateTriggers()`)
- [x] 1.4 Rename `_pauseBetweenTwoStepsMS` → `_pauseBetweenStepsMs` (member declaration, `addToConfig()`, `readFromConfig()`, `processStateMachine()`)

## 2. Change Default Pins to -1

- [x] 2.1 Set `_topTriggerPin` default from 22 to -1
- [x] 2.2 Set `_bottomTriggerPin` default from 23 to -1
- [x] 2.3 Set `_ldrPin` default from 34 to -1
- [x] 2.4 Update `readFromConfig()` fallback defaults for all three pins to -1

## 3. Active Level Dropdown

- [x] 3.1 In `appendConfigData()`, emit `addDropdown("TopTriggerActiveLevel", "LOW;0,HIGH;1")` and `addDropdown("BottomTriggerActiveLevel", "LOW;0,HIGH;1")`

## 4. Input Clamping in readFromConfig()

- [x] 4.1 Clamp `_lightLevelThreshold` and `_lightLevelHystUp`/`_lightLevelHystDn` to `qoi(0, 4095)`
- [x] 4.2 Clamp `_lightLevelStableBufLen` to `qoi(1, 32)`
- [x] 4.3 Clamp `_lightLevelReadoutsPerSecond` to `qoi(1, 100)`
- [x] 4.4 Clamp `_pauseBetweenStepsMs` to `qoi(0, 30000)`
- [x] 4.5 Clamp `_fadeUpTimeMs`/`_fadeDownTimeMs`/`_fadeAmbientOnOffTimeMs` to `qoi(0, 60000)`

## 5. Update README

- [x] 5.1 Add "WLED Prerequisites" section with segment setup, master ON/brightness requirements, enabling instructions
- [x] 5.2 Update parameter tables with all renamed fields and new defaults (-1 for pins)
- [x] 5.3 Update "Updating from Upstream WLED" section if needed
