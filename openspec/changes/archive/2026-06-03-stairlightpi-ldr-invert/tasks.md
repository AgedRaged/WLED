## 1. Add member variable and config serialization

- [x] 1.1 Add `bool _ldrInvert = false;` to member variables (LDR sensor section)
- [x] 1.2 Add `ldr[F("LDRinvert")] = _ldrInvert;` to `addToConfig()`
- [x] 1.3 Add `configComplete &= getJsonValue(ldr[F("LDRinvert")], _ldrInvert, false);` to `readFromConfig()`
- [x] 2.1 In `readLDR()`, compute `uint16_t effective = _ldrInvert ? (4095 - _ldrSmoothed) : _ldrSmoothed;` and use `effective` in the threshold comparisons
- [x] 3.1 Add `LDRinvert` row to the LDR Sensor table in README.md