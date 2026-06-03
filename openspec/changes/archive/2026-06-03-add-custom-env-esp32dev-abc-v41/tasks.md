## 1. Create platformio_override.ini

- [x] 1.1 Create `platformio_override.ini` at project root with `[env:esp32dev_ABC_v41]` extending `esp32dev`
- [x] 1.2 Set `board_build.f_flash = 80000000L` for maximum flash speed
- [x] 1.3 Set `upload_speed = 921600` for fast flashing
- [x] 1.4 Add `-D WLED_DEBUG` to build_flags for debug mode
- [x] 1.5 Set `board_build.flash_mode = dio` to match the parent `esp32dev` environment

## 2. Verify build

- [x] 2.1 Run `npm run build` to regenerate web UI headers
- [x] 2.2 Run `pio run -e esp32dev_ABC_v41` and confirm successful compilation
