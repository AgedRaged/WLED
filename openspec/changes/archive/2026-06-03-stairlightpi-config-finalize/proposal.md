## Why

Die StairLightPi-Usermod-Konfiguration hat Inkonsistenzen und Unsicherheiten: Parameter-Namen sind uneinheitlich (`FadeOffTimeMs` impliziert nur "off", dabei regelt es beide Richtungen), Default-Pins belegen GPIOs die auf frischen Boards Konflikte verursachen können, Active-Level erlauben unsinnige Werte, und freie Eingabefelder haben keine Bereichsprüfung. Ausserdem fehlen in der README die grundlegenden WLED-Voraussetzungen für die Animation.

## What Changes

- **BREAKING** `FadeOffTimeMs` → `FadeAmbientOnOffTimeMs`
- **BREAKING** `TopDebounceMs` → `TopTriggerDebounceMs`
- **BREAKING** `BottomDebounceMs` → `BottomTriggerDebounceMs`
- **BREAKING** `PauseBetweenTwoStepsMS` → `PauseBetweenStepsMs`
- Default-Pins aller Eingänge auf `-1` (unassigned)
- `TopTriggerActiveLevel` / `BottomTriggerActiveLevel` als Dropdown (LOW/HIGH)
- Input-Clamping für alle freien Config-Felder in `readFromConfig()`
- READNE: Neuer Abschnitt "WLED Prerequisites" (Segmente, Brightness, etc.)

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `config-naming-consistency`: Zusätzliche Renames (4 Keys, siehe oben)
- `settings-ui-layout`: Active Level als Dropdown statt Zahleneingabe
- `readme-documentation`: Neuer Abschnitt "WLED Prerequisites", aktualisierte Parametertabelle

## Impact

- `usermod_StairLightPi.h`: Member-Variablen, `addToConfig()`, `readFromConfig()`, `appendConfigData()`
- `README.md`: Neue Sektion + aktualisierte Parameter
- Bestehende JSON-Configs verlieren alte Keys → Migration nötig (Fallback auf Defaults)
- Kein API/ABI-Impact, reine Usermod-interne Änderungen
