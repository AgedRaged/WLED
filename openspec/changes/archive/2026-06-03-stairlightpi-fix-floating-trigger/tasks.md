## 1. Pin Configuration Fix

- [x] 1.1 Change `setup()` pinMode for trigger pins: use `INPUT_PULLDOWN` when `triggerActiveLevel == 1` instead of plain `INPUT`

## 2. Build & Verify

- [x] 2.1 Build firmware (`pio run -e esp32dev_ABC_v41`)
- [x] 2.2 Flash to device and verify no phantom triggers on floating active-high pin
