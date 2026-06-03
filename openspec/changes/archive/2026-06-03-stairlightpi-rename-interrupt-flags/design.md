## Context

The StairLightPi usermod has two boolean config parameters that were originally named `UpwardsInterruptEnable` and `DownwardsInterruptEnable`. After the `stairlightpi-interrupt-rework` change, these flags no longer gate trigger detection or control direction reversal — they only control whether a trigger extends the all-lit pause timer (`_reversePauseTimeMS`). Their names are now misleading.

The change is a pure rename + reorder across:
- C++ member variable names (2 occurrences each)
- JSON config keys in `addToConfig` / `readFromConfig` (2 occurrences each)
- Config UI ordering in `appendConfigData`
- State machine references in `processStateMachine` (4 occurrences each)
- README documentation

## Goals / Non-Goals

**Goals:**
- Rename `_upwardsInterruptEnable` → `_extendReversePauseTimeOnTopTrigger` and config key `UpwardsInterruptEnable` → `ExtendReversePauseTimeOnTopTrigger`
- Rename `_downwardsInterruptEnable` → `_extendReversePauseTimeOnBtmTrigger` and config key `DownwardsInterruptEnable` → `ExtendReversePauseTimeOnBtmTrigger`
- Reorder the two fields in JSON config and UI to appear right after `BottomDebounceMs` (logical grouping with debounce timing)
- Update README to reflect new names and order

**Non-Goals:**
- No behavioral or logic changes
- No changes to other StairLightPi parameters or other usermods
- No migration of existing saved configs (intentional: old keys silently default to `true`)

## Decisions

| Decision | Rationale | Alternatives Considered |
|----------|-----------|------------------------|
| Suffix `OnTopTrigger`/`OnBtmTrigger` instead of direction-based names | The flags are associated with specific trigger pins, not movement direction. `OnTopTrigger` is unambiguous. | `Upwards`/`Downwards` (misleading — no longer direction-based), `OnTrigger1`/`OnTrigger2` (less descriptive) |
| Short form `Btm` instead of `Bottom` in variable name | Matches existing `_bottomTriggerPin` style in the codebase (abbreviated but clear). | `Bottom` (more verbose, consistent with `_bottomTriggerPin` which already uses full word — but the new name is already long) |
| Reorder to immediately after `BottomDebounceMs` | Logical grouping: trigger pins → active levels → debounce → extension flags. All four trigger-related bools are now adjacent. | Keep at end (no improvement), reorder UI only without changing JSON order (inconsistency) |
| No config migration | A rename in JSON key is a breaking change regardless. Silent fallback to default `true` is safe and simple. | Read old keys as fallback (adds complexity for a temporary migration), add migration in `readFromConfig` (over-engineered) |

## Risks / Trade-offs

- **[Config loss]** Saved configs with old key names will lose these settings → Mitigation: defaults are `true` (safe default); the rename is a one-time event
- **[Merge conflict]** This file is actively being worked on → Mitigation: coordinate with any concurrent StairLightPi changes; change is mechanical (search-and-replace)
- **[Missed reference]** A usage of the old variable name could be missed → Mitigation: after rename, verify with a build (`pio run -e esp32dev`) to catch any undefined references