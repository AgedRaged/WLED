## Context

The StairLightPi usermod configures trigger pins in `setup()` based on `_triggerActiveLevel`:

```cpp
pinMode(_topTriggerPin, _topTriggerActiveLevel == 1 ? INPUT : INPUT_PULLUP);
```

When `triggerActiveLevel == 1` (HIGH = active), `pinMode` uses plain `INPUT` — no pull resistor. If the pin is left floating (e.g., sensor disconnected, unused wire), ambient noise causes rapid 0/1 transitions. The debounce logic sees these transitions, resetting its timer each time. When noise briefly stabilizes for the debounce window (default 50ms), a false trigger fires.

The fix must ensure trigger pins always have a defined idle state regardless of active level configuration.

## Goals / Non-Goals

**Goals:**
- Eliminate phantom triggers when a trigger pin is floating
- Maintain compatibility with existing active-low (default) wiring
- Support active-high sensors correctly with a stable inactive state
- Minimal code change — two lines (`pinMode` calls in `setup()`)

**Non-Goals:**
- Hardware debouncing (RC filter) — this is a software-only fix
- Hardware pulldown for GPIOs 34–39 (ESP32 input-only pins lack pull resistors — those pins are unsuitable as trigger inputs and this should be documented, not engineered around)

## Decisions

| Decision | Choice | Rationale |
|---|---|---|
| Active-high pull strategy | `INPUT_PULLDOWN` | ESP32 internal pulldown (~45µA) provides a defined LOW state for floating pins. Active-high sensors that drive the pin HIGH can easily overcome this weak pulldown. |
| Active-low pull strategy | `INPUT_PULLUP` (existing) | Already correct and unchanged. Default HIGH with trigger pulling LOW. |
| Documentation | Add comment in `appendConfigData` GPIO list | Pins 34–39 appear in the dropdown but should be marked as unsuitable for trigger pins. A brief note in the usermod README or a tooltip in the UI config is sufficient. |

Alternatives considered:
- **Always INPUT_PULLUP + invert in software**: Would force active-high sensors to work in inverted mode, confusing users who set `triggerActiveLevel = 1`.
- **Software noise rejection (N consecutive reads)**: More complex, adds latency, doesn't address the root cause (floating pin).
- **No change, user must add external pulldown resistor**: Works but is unfriendly — internal pulldown is available and free.

## Risks / Trade-offs

- **No pulldown on GPIOs 34–39**: These are input-only pins on ESP32. If a user configures a trigger on these, phantom triggers can still occur. **Mitigation**: Document this limitation.
- **Weak pulldown (45µA)**: Sufficient for floating pins but may be overcome by coupled noise on long unconnected wires (>1m). **Mitigation**: The debounce logic still provides some filtering; users with noisy environments should use external pulldown resistors.
- **INPUT_PULLDOWN not available on ESP8266**: Not a concern — this change is in ESP32 code path (`ARDUINO_ARCH_ESP32`). ESP8266 has no input-only pins and `INPUT_PULLDOWN` works on all GPIOs.
