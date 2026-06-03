## 1. Modify makeColor()

- [x] 1.1 Change `makeColor(uint8_t brightness)` to accept no color parameter; replace `RGBW32(0,0,0,brightness)` with the primary color from `segment(0).col[0]`
- [x] 1.2 Add fallback: if `strip.getSegmentsNum() == 0`, use warm-white (`RGBW32(0,0,0,brightness)`)
- [x] 1.3 Retain existing `gamma32inv(col)` guard when `gammaCorrectCol` is true
- [x] 1.4 Retain existing `scaleBrightness()` call for master brightness scaling

## 2. Build and Verify

- [x] 2.1 Run `npm run build`
- [x] 2.2 Run `npm test`
- [x] 2.3 Run `pio run -e esp32dev`
