## 1. Add _fadeOffTimeMs member and config serialization

- [x] 1.1 Add `uint16_t _fadeOffTimeMs = 800;` member variable (Timing section)
- [x] 1.2 Add `timing[F("FadeOffTimeMs")] = _fadeOffTimeMs;` to `addToConfig()`
- [x] 1.3 Add `configComplete &= getJsonValue(timing[F("FadeOffTimeMs")], _fadeOffTimeMs, 800);` to `readFromConfig()`

## 2. Implement smoothstep easing and off-time duration in processFades()

- [x] 2.1 In `processFades()`, add off-time duration logic: if `_fadeFrom[s] == 0 || _fadeTarget[s] == 0`, use `_fadeOffTimeMs`
- [x] 2.2 In `processFades()`, replace linear interpolation `range * elapsed / duration` with smoothstep easing: `t = elapsed/duration; t = t*t*(3-2*t); result = from + range * t;`

## 3. Update README

- [x] 3.1 Add `FadeOffTimeMs` row to the Timing table in README.md

## 4. Build verification

- [x] 4.1 Run `npm run build` and `pio run -e esp32dev`
