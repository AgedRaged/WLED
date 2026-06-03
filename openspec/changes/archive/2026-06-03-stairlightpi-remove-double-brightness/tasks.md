## 1. Remove double brightness scaling from makeColor

- [x] 1.1 In `makeColor()`, replace `scaleBrightness(brightness)` with just `brightness` — the bus layer handles master brightness scaling once
- [x] 1.2 Verify build: `npm run build` and `pio run -e esp32dev`
