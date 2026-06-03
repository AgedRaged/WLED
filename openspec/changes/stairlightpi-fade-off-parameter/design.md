## Context

The `processFades()` method performs linear interpolation between `_fadeFrom[s]` and `_fadeTarget[s]`. Human perception of brightness is logarithmic (Weber-Fechner law), so linear fades feel jerky at low brightness levels. The same `_fadeUpTimeMs` / `_fadeDownTimeMs` durations serve both 0↔8 and 8↔128 transitions, making it impossible to tune them independently.

## Goals / Non-Goals

**Goals:**
- Add `_fadeOffTimeMs` config parameter for transitions involving `_lightOffLevel` (0)
- Replace linear interpolation with `smoothstep(t) = t²(3-2t)` in `processFades()`
- Update README with the new parameter

**Non-Goals:**
- No changes to the state machine
- No changes to other config parameters
- No breaking changes to existing config schema

## Decisions

| Decision | Rationale |
|----------|-----------|
| `smoothstep(t)` over `easeOutCubic` | Smoothstep is symmetric (nice for both 0→N and N→0), computable with integer math via fixed-point. No `sqrt` or `pow` needed. |
| Single `_fadeOffTimeMs` for both 0→N and N→0 | The user's complaint is about both directions feeling jerky. One parameter is simpler and sufficient. |
| Condition: `_fadeFrom[s] == 0 \|\| _fadeTarget[s] == 0` | Precisely identifies the two off↔dim transitions (ST_IDLE↔ST_DARK). Does not affect 8↔128 fades. |

## Risks / Trade-offs

- **Risk**: smoothstep changes the duration "feel" — middle of the fade is faster, ends are slower. **Mitigation**: Default durations remain the same (300ms for 8↔128), so the overall perceived length is similar but the endpoint behavior is smoother.
