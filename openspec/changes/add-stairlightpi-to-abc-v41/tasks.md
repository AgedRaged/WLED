## 1. Configure Build Environment

- [x] 1.1 Add `custom_usermods = stairlight_pi` to the `[env:esp32dev_ABC_v41]` section in `platformio_override.ini`

## 2. Verify Build

- [x] 2.1 Run `npm run build` to regenerate web UI headers
- [x] 2.2 Run `pio run -e esp32dev_ABC_v41` and confirm successful compilation with StairLightPi usermod included
