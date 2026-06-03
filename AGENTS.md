# AGENTS.md — WLED Coding Agent Reference

WLED is C++ firmware for ESP32/ESP8266 microcontrollers controlling addressable LEDs,
with a web UI (HTML/JS/CSS). Built with PlatformIO (Arduino framework) and Node.js tooling.

See also: `.github/copilot-instructions.md`, `.github/agent-build.instructions.md`,
`docs/cpp.instructions.md`, `docs/web.instructions.md`, `docs/cicd.instructions.md`.

## Prerequisites

| Requirement | How to install |
|---|---|
| Node.js >= 20 (see `.nvmrc`) | `nvm use` or install manually |
| PlatformIO | `pip install -r requirements.txt` |

## Build Commands

| Command | Purpose | Timeout |
|---|---|---|
| `npm ci` | Install Node.js deps (required first) | 30s |
| `npm run build` | Build web UI into `wled00/html_*.h` / `wled00/js_*.h` | 30s |
| `npm run build -- -f` | Force rebuild (skip incremental check) | 30s |
| `npm test` | Run test suite (Node.js built-in `node --test`) | 2 min |
| `npm run dev` | Watch mode — auto-rebuilds web UI on changes | continuous |
| `pio run -e esp32dev` | Build firmware (ESP32, most common target) | 30 min |
| `pio run -e nodemcuv2` | Build firmware (ESP8266) | 30 min |

**Always run `npm ci && npm run build` before `pio run`.** The web UI build generates
required C headers for firmware compilation.

### Running a Single Test

Tests use Node.js built-in test runner (`node:test`). The single test file is
`tools/cdata-test.js`. Run it with:

```sh
npm test                   # runs all tests via `node --test`
node --test tools/cdata-test.js  # run just that file directly
```

There are no C++ unit tests. Firmware is validated by successful compilation across
target environments. Always build after code changes: `pio run -e esp32dev`.

### Common Firmware Environments

Default envs (from `platformio.ini`): `nodemcuv2`, `esp8266_2m`, `esp01_1m_full`,
`nodemcuv2_160`, `esp32dev`, `esp32_eth`, `esp32_wrover`, `lolin_s2_mini`,
`esp32c3dev`, `esp32s3dev_16MB_opi`, `esp32s3dev_8MB_opi`, `esp32s3dev_8MB_qspi`,
`esp32s3_4M_qspi`, `usermods`.

Fastest for validation: `pio run -e esp32dev`.

### Recovery / Troubleshooting

```sh
rm -f wled00/html_*.h wled00/js_*.h && npm run build  # clean + rebuild UI
pio run --target clean           # clean PlatformIO build artifacts
rm -rf node_modules && npm ci    # reinstall Node.js deps
```

## Architecture

```
wled00/              # Firmware source (C++)
  data/              # Web UI source (HTML/JS/CSS — tab indentation)
  wled_main.cpp      # Arduino entrypoint: setup()/loop() → WLED::instance()
  wled.cpp/h         # Core WLED class (init, connection, main loop)
  wled_math.cpp      # Math helpers (sin8_t, perlin8, etc.)
  FX.cpp             # Built-in effect functions
  FX_fcn.cpp         # Hot-path pixel pipeline functions
  const.h            # Compile-time constants, usermod IDs, feature flags
  fcn_declare.h      # Global function declarations
  html_*.h/js_*.h    # Auto-generated (NEVER edit or commit)
  src/               # Bundled deps (ArduinoJson@5.13.5, E131, Time, etc.)
usermods/            # Community usermods (each has library.json + .cpp/.h)
  user_fx/           # Official usermod for adding custom effects
  EXAMPLE/           # Template — never modify, copy it
pio-scripts/         # PlatformIO build scripts (Python)
tools/               # Node.js: cdata.js (build script) + cdata-test.js
docs/                # Coding conventions (C++, web, CI/CD)
```

## Web UI (wled00/data/)

- **Tab indentation** for HTML, JS, CSS
- Use helpers from `common.js` rather than duplicating
- Run `npm run build` after edits to regenerate headers
- Test locally: `cd wled00/data && python3 -m http.server 8080`
- **Never edit** `wled00/html_*.h` or `wled00/js_*.h` directly

## Usermod Pattern

Add custom effects via `usermods/user_fx/` (see its README). For other usermods,
copy `usermods/EXAMPLE/` (never edit it), then:
- Add usermod ID to `wled00/const.h:160`
- Activate via `custom_usermods = <name>` in `platformio_override.ini`
- The `usermods` env (`pio run -e usermods`) activates all usermods

## C++ Code Style (see `docs/cpp.instructions.md`)

- **2-space indentation** (no tabs)
- camelCase functions/vars, PascalCase classes, UPPER_CASE macros
- Include `"wled.h"` as primary project header
- No C++ exceptions — use return codes and `DEBUG_PRINTF()`/`DEBUG_PRINTLN()`
- Math: use `sin8_t()`/`cos8_t()` (NOT `sin8()`/`cos8()`), `perlin8`/`perlin16`, `sin_approx()`/`cos_approx()`
- Feature flags: `WLED_DISABLE_*` and `WLED_ENABLE_*` (exact spelling matters — misspellings silently ignored)
- `delay(1)` in custom FreeRTOS tasks (NOT `yield()`); no `delay()` in effects
- `IRAM_ATTR`, `WLED_O2_ATTR`, `__attribute__((hot))` on hot-path pixel functions

### Feature Flag Reference

`WLED_DISABLE_*`: 2D, ADALIGHT, ALEXA, BROWNOUT_DET, ESPNOW, FILESYSTEM,
HUESYNC, IMPROV_WIFISCAN, INFRARED, LOXONE, MQTT, OTA, PARTICLESYSTEM1D,
PARTICLESYSTEM2D, PIXELFORGE, WEBSOCKETS

`WLED_ENABLE_*`: ADALIGHT, AOTA, DMX, DMX_INPUT, DMX_OUTPUT, FS_EDITOR, GIF,
HUB75MATRIX, JSONLIVE, LOXONE, MQTT, PIXART, PXMAGIC, USERMOD_PAGE, WEBSOCKETS,
WPA_ENTERPRISE

## CI/CD

CI runs on every push/PR via `.github/workflows/wled-ci.yml` → `build.yml`:
1. `npm test` (Node.js test suite)
2. Firmware compilation for all `default_envs` (~22 targets)
3. Post-link validation of usermod linkage (`validate_modules.py`)

## General Rules

- PRs target `main` branch
- No force-push on open PRs
- Changes to `platformio.ini` require maintainer approval
- Never edit or commit auto-generated `wled00/html_*.h` / `wled00/js_*.h`
- Remove dead/unused code — justify or delete it
- Verify feature-flag spelling exactly (misspellings silently ignored)
