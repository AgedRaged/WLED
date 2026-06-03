## 1. Replace pin dropdown generation

- [x] 1.1 Remove the `esp32Pins[]`, `esp8266Pins[]` arrays and the `#ifdef` pin selection block from `appendConfigData()`
- [x] 1.2 Remove the `addDropdown()`/`addOption()` loop and replace with `makePinSelect()` calls: `makePinSelect('Trigger_TopTriggerPin',0)`, `makePinSelect('Trigger_BottomTriggerPin',0)`, `makePinSelect('LDR_Sensor_LdrPin',4)`
- [x] 1.3 Simplify `validateConfig` to `function(){return true;}` since pin conflicts are handled natively
- [x] 1.4 Remove unused `fields[]` array