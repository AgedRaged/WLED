## 1. Configure Build Environment

- [x] 1.1 Change `custom_usermods = stairlight_pi` to `custom_usermods = stairlight_pi audioreactive` in the `[env:esp32dev_ABC_v41]` section of `platformio_override.ini`

## 2. Build and Flash

- [x] 2.1 Run `npm run build` to regenerate web UI headers
- [x] 2.2 Run `pio run -e esp32dev_ABC_v41` and confirm successful compilation
- [ ] 2.3 Flash the compiled binary to the device
