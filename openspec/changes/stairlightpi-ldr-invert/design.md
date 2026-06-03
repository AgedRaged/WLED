## Context

The `readLDR()` method compares `_ldrSmoothed` directly against `_lightLevelThreshold` to determine dark/bright. This assumes the LDR is wired to VCC (higher ADC = brighter). When wired to GND, the signal is inverted. Rather than requiring hardware changes, a config boolean can invert the reading before comparison.

## Goals / Non-Goals

**Goals:**
- Add `_ldrInvert` boolean member (default false)
- Invert `_ldrSmoothed` as `4095 - _ldrSmoothed` before threshold comparison when `_ldrInvert == true`
- Add config serialization in `addToConfig()` / `readFromConfig()` under the "LDR Sensor" section
- Update README

**Non-Goals:**
- No changes to trigger logic or state machine
- No changes to `appendConfigData()` (the framework auto-renders booleans as checkboxes)

## Decisions

| Decision | Rationale | Alternatives Considered |
|----------|-----------|------------------------|
| Invert the smoothed value (`4095 - val`) before threshold check | Keeps the threshold/hysteresis logic identical, just flips the input. Simple and testable. | Invert the comparison operators (more complex, error-prone), use a different threshold variable (unnecessary duplication) |
| Add to `readLDR()` as `uint16_t effective = _ldrInvert ? (4095 - _ldrSmoothed) : _ldrSmoothed;` | Single line change, minimal diff. | Invert in the buffer fill step (affects logged values) |
| Config key `LDRinvert` | Matches camelCase convention of other config keys. | `InvertLDR` (less natural name) |

## Risks / Trade-offs

- **[Minimal risk]** Simple boolean toggle, no edge cases. Default `false` preserves existing behavior.