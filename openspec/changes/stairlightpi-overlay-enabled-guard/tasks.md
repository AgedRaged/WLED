## 1. Add enabled guard to handleOverlayDraw

- [x] 1.1 Add `if (!enabled) return;` at the top of `handleOverlayDraw()` in `usermod_StairLightPi.h`
- [x] 1.2 Verify fix: rebuild web UI (`npm run build`) and compile firmware (`pio run -e esp32dev`)
