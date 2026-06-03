## 1. Rename FadeUpTime to FadeUpTimeMs

- [x] 1.1 Rename member variable `_fadeUpTime` → `_fadeUpTimeMs` in class declaration
- [x] 1.2 Rename JSON config key `FadeUpTime` → `FadeUpTimeMs` in `addToConfig()`
- [x] 1.3 Rename JSON config key `FadeUpTime` → `FadeUpTimeMs` in `readFromConfig()`
- [x] 1.4 Update `processFades()` to reference `_fadeUpTimeMs`

## 2. Rename FadeDownTime to FadeDownTimeMs

- [x] 2.1 Rename member variable `_fadeDownTime` → `_fadeDownTimeMs` in class declaration
- [x] 2.2 Rename JSON config key `FadeDownTime` → `FadeDownTimeMs` in `addToConfig()`
- [x] 2.3 Rename JSON config key `FadeDownTime` → `FadeDownTimeMs` in `readFromConfig()`
- [x] 2.4 Update `processFades()` to reference `_fadeDownTimeMs`

## 3. Update README

- [x] 3.1 Add `FadeUpTimeMs` and `FadeDownTimeMs` to README Timing table (were previously missing)
- [x] 3.2 Expand `UpwardsInterruptEnable` description: explain bottom trigger during upward sequence reverses direction
- [x] 3.3 Expand `DownwardsInterruptEnable` description: explain top trigger during downward sequence reverses direction

## 4. Build and verify

- [x] 4.1 Run `npm run build` to regenerate web UI headers
- [x] 4.2 Run `npm test` to verify no regressions
- [x] 4.3 Run `pio run -e esp32dev_ABC_v41` to verify firmware compilation
