## Context

`appendConfigData()` in `usermod_StairLightPi.h` enthält zwei fehlerhafte `addDropdown()`-Aufrufe. Die WLED-JS-Funktion `addDD(um, fld)` erwartet `(UsermodPrefix, Feldname)`, nicht `(Feldname, Optionen)`. Dropdown-Optionen müssen separat via `addOption(dd, label, value)` gesetzt werden. Da `TopTriggerActiveLevel` unter der JSON-Gruppe `Trigger` liegt, lautet der korrekte Feldpfad `Trigger:TopTriggerActiveLevel`.

## Goals / Non-Goals

**Goals:**
- `TopTriggerActiveLevel` und `BottomTriggerActiveLevel` als funktionierende Dropdowns (LOW/HIGH)

**Non-Goals:**
- Keine Änderungen an Config-Keys, Logik oder README

## Decisions

Pattern aus `audioreactive` Usermod übernehmen:

```cpp
uiScript.print(F("dd=addDropdown(ux,'Trigger:TopTriggerActiveLevel');"));
uiScript.print(F("addOption(dd,'LOW',0);"));
uiScript.print(F("addOption(dd,'HIGH',1);"));
```

- `ux` ist vorher auf `'StairLightPi'` gesetzt
- `addDropdown()` konvertiert `<input name="StairLightPi:Trigger:TopTriggerActiveLevel">` zu `<select>`
- `addOption()` fügt `<option value="0">LOW</option>` und `<option value="1">HIGH</option>` hinzu
- Die Variable `dd` wird nicht weiter verwendet, aber die Zuweisung ist Konvention

## Risks / Trade-offs

- Keine — reiner Bugfix, der bestehende kaputte Aufrufe ersetzt
