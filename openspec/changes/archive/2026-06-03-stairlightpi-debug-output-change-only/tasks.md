## 1. Change-Detection Debug Variables

- [x] 1.1 Replace debug tracking variables: remove `_ldrDebugTimer`, add `_debugLoopPrevEnabled`, `_debugLoopPrevDark`, `_debugLoopPrevStable`, `_debugLoopPrevTopFired`, `_debugLoopPrevBotFired` (keep `_debugPrevState` for state machine)

## 2. Change-Detection Logic

- [x] 2.1 Replace LDR periodic throttle (`_ldrDebugTimer`) with change-detection comparing `_isDark`/`_isStable` against `_debugLoopPrevDark`/`_debugLoopPrevStable`
- [x] 2.2 Replace loop summary unconditional print with change-detection — print only when any tracked variable differs from its `_debugLoopPrev*` counterpart

## 3. Build Verification

- [x] 3.1 Run `pio run -e esp32dev_ABC_v41` to verify compilation
