## Why

Die `addDropdown()`-Aufrufe für `TopTriggerActiveLevel` und `BottomTriggerActiveLevel` in `appendConfigData()` waren fehlerhaft: (1) falsche Parameter-Reihenfolge, (2) fehlende `addOption()`-Aufrufe und (3) falscher Feldpfad (Gruppe `Trigger:` fehlte). Die Felder erscheinen daher weiterhin als freie Zahlenfelder statt als Dropdown.

## What Changes

- Korrigiere `addDropdown()`-Aufrufe: `dd=addDropdown(ux,'Trigger:TopTriggerActiveLevel')` + `addOption(dd,'LOW',0)` / `addOption(dd,'HIGH',1)`
- Gleiches für `BottomTriggerActiveLevel`
- Entferne die alten, fehlerhaften `addDropdown()`-Aufrufe mit zweitem String-Argument

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `settings-ui-layout`: ActiveLevel rendert als Dropdown (LOW/HIGH) statt Zahlenfeld

## Impact

- `usermod_StairLightPi.h`: Nur `appendConfigData()`-Methode
