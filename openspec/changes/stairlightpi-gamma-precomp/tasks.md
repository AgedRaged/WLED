## 1. Add gamma pre-compensation to makeColor

- [x] 1.1 In `makeColor()`, add `if (gammaCorrectCol) col = gamma32inv(col);` after computing the raw color value
- [x] 1.2 Verify build: `npm run build` and `pio run -e esp32dev`
