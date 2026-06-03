## Context

The StairLightPi usermod has 6 time-based configuration fields. Four already carry an `Ms` or `MS` suffix: `TopDebounceMs`, `BottomDebounceMs`, `PauseBetweenTwoStepsMS`, `ReversePauseTimeMS`. Two do not: `FadeUpTime`, `FadeDownTime`. This is inconsistent and potentially confusing.

The README's `UpwardsInterruptEnable` and `DownwardsInterruptEnable` descriptions are one-liners ("Allow upwards movement to be interrupted") that don't explain what interruption means — whether the movement reverses, stops, or continues.

## Goals / Non-Goals

**Goals:**
- Rename `FadeUpTime` → `FadeUpTimeMs` (JSON key and member variable)
- Rename `FadeDownTime` → `FadeDownTimeMs` (JSON key and member variable)
- Update `readFromConfig()` defaults to use new key names
- Update `addToConfig()` to emit new key names
- Update all internal references to renamed member variables
- Update README.md with new field names and expanded interrupt descriptions

**Non-Goals:**
- No behavioral changes to the fade logic or state machine
- No changes to other config fields or their naming conventions
- No migration path for existing saved configs (re-save required)

## Decisions

### Decision 1: Rename both member variables and JSON keys

Both the C++ member variable (`_fadeUpTime`) and the JSON config key (`FadeUpTime`) will be renamed to `_fadeUpTimeMs` and `FadeUpTimeMs` respectively. This keeps internal and external naming consistent. The alternative (rename only JSON key but not the variable) would create internal inconsistency and make the code harder to read.

### Decision 2: No migration for saved config

There is no versioning mechanism for usermod configs in WLED. A rename of JSON keys means old saved values under `FadeUpTime`/`FadeDownTime` will be silently ignored and replaced with defaults (300ms). Users must re-save their config after update. This matches the pattern from the previous UI restructuring change.

## Risks / Trade-offs

- **Breaking change**: Existing saved configs lose `FadeUpTime`/`FadeDownTime` values → users must re-save. Acceptable, documented in README.
- **README drift**: Ensure README stays in sync with actual field names after this change.
