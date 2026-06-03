## Context

Der StairLightPi-Usermod hat schrittweise viele Features bekommen, aber die Konfiguration wurde nie systematisch bereinigt. Aktuell existieren vier Probleme: (1) uneinheitliche/irreführende Parameter-Namen, (2) Default-Pins die auf frischen Boards Konflikte auslösen, (3) keine Eingabevalidierung, (4) fehlende WLED-Grundvoraussetzungen in der README.

Alle Änderungen betreffen ausschliesslich die Dateien `usermod_StairLightPi.h` und `README.md` im Usermod-Ordner. PinManager, State Machine Logik oder Bus-Interaktion bleiben unverändert.

## Goals / Non-Goals

**Goals:**
- Breaking Renames auf konsistente Namen (Config-Keys + Member-Variablen)
- Default-Pins auf -1 für sicheren Erstbetrieb
- Active Level als Dropdown (LOW/HIGH) statt freiem Zahlenfeld
- Input-Clamping in `readFromConfig()` für alle Config-Felder
- README um "WLED Prerequisites"-Abschnitt ergänzen

**Non-Goals:**
- Keine Änderungen an der State-Machine-Logik
- Keine neuen Features oder Parameter
- Kein Overlay/Show-Mechanismus (bleibt bei `handleOverlayDraw()`)

## Decisions

1. **Renames in einem Schritt** — alle 4 Renames (`FadeOffTimeMs→FadeAmbientOnOffTimeMs`, `TopDebounceMs→TopTriggerDebounceMs`, `BottomDebounceMs→BottomTriggerDebounceMs`, `PauseBetweenTwoStepsMS→PauseBetweenStepsMs`) werden gleichzeitig umgesetzt. Die alten Config-Keys werden in `readFromConfig()` nicht mehr ausgelesen → Fallback auf Default. Eine Migration alter Configs ist nicht vorgesehen (User muss neu konfigurieren).

2. **Dropdown via `addDropdown()` im Usermod-UI-Script** — WLEDs `addDropdown()` erzeugt einen `<select>` mit key-value Paaren. Die Werte 0/1 bleiben im JSON erhalten, aber das UI erlaubt nur LOW/HIGH Auswahl.

3. **Clamping mit `qoi()` (= `constrain()`)** — direkt nach jedem `getJsonValue()`-Aufruf in `readFromConfig()`. Typische Pattern: `_value = constrain(_value, min, max)`. Der Default-Wert in `getJsonValue()` bleibt drin, clamping überschreibt falls nötig.

4. **Segment 0 = unterste Stufe** — wird in der README dokumentiert. Die Richtung (UPWARDS/DOWNWARDS) ergibt sich aus dem auslösenden Trigger (Top/Bottom), nicht aus der Segment-Reihenfolge.

## Risks / Trade-offs

- **Breaking Change**: Bestehende Installationen verlieren nach dem Update ihre konfigurierten Werte für umbenannte Keys → User muss Config neu setzen. Bewusst akzeptiert, da es sich um ein Hobby-Projekt handelt und die Usermod-Basis sich noch formt.
- **`PauseBetweenStepsMs` (vorher `PauseBetweenTwoStepsMS`)**: Der kürzere Name ist weniger selbsterklärend, aber konsistent mit den anderen `Ms`-suffigierten Feldern.
- **Clamping in `readFromConfig()` vs. Setter**: Clamping beim Lesen ist einfacher und deckt sowohl UI-als auch JSON-API-Änderungen ab. Nachteil: Werte werden stillschweigend korrigiert statt einen Fehler zu melden.
