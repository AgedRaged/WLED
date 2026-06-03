## 1. Add Fade Time Member Variables

- [x] 1.1 Add `uint16_t _fadeUpTime = 300;` and `uint16_t _fadeDownTime = 300;` to the private section of `UsermodStairLightPi` class (near existing timing parameters around line 28)

## 2. Update processFades() to Use Configurable Fade Times

- [x] 2.1 Replace hardcoded `uint16_t fadeDuration = 300;` in `processFades()` with conditional logic: use `_fadeUpTime` when `_fadeTarget[s] > _fadeBrightness[s]` (increasing), use `_fadeDownTime` when `_fadeTarget[s] < _fadeBrightness[s]` (decreasing)

## 3. Add Fields to Config Persistence

- [x] 3.1 Add `top[FPSTR(_enabled)] = enabled;`, `top[F("FadeUpTime")] = _fadeUpTime;`, and `top[F("FadeDownTime")] = _fadeDownTime;` to `addToConfig()` method
- [x] 3.2 Add `configComplete &= getJsonValue(top[FPSTR(_enabled)], enabled, true);`, `configComplete &= getJsonValue(top[F("FadeUpTime")], _fadeUpTime, 300);`, and `configComplete &= getJsonValue(top[F("FadeDownTime")], _fadeDownTime, 300);` to `readFromConfig()` method

## 4. Build Verification

- [x] 4.1 Run `npm ci && npm run build` to ensure web UI builds cleanly
- [x] 4.2 Run `pio run -e esp32dev` to verify firmware compilation
