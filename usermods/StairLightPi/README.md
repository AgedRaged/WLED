# StairLightPi Usermod

Implements a stair lighting state machine for WLED. Controls LED strips arranged across stair steps, with top/bottom trigger inputs (e.g. light barriers, PIR sensors) and ambient light sensing via LDR.

---

## WLED Prerequisites

- **Segment count** MUST equal the number of stair steps. Create one segment per step in the LED Preferences page.
- **Segment order**: Segment 0 MUST be the lowest (first) step, the last segment MUST be the highest (top) step. Segments ordered from bottom to top in physical stair order.
- **Master ON** switch MUST be active.
- **Master Brightness** MUST be greater than 0.
- **Usermod enabled**: The usermod MUST be enabled via the Config page `enabled` checkbox or the Info tab toggle button (`/json/state`).
- **Overlay**: The usermod's `handleOverlayDraw()` renders stair pixels automatically — no manual overlay configuration is needed.
- **Animation Color**: The stair animation uses the primary color (`colors[0]`) from segment 0. Set any color via the WLED color wheel. If no segments are defined, falls back to warm white.

---

## Configuration Parameters

### Trigger Inputs

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `TopTriggerpin` | int8_t | -1 | -1 or valid GPIO | Pin for top-of-stairs sensor. Use `-1` to disable. |
| `BottomTriggerpin` | int8_t | -1 | -1 or valid GPIO | Pin for bottom-of-stairs sensor. Use `-1` to disable. |
| `TopTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Active level for top trigger. |
| `BottomTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Active level for bottom trigger. |
| `TopTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Debounce time for top trigger (ms). Increase if noise causes false triggers. |
| `BottomTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Debounce time for bottom trigger (ms). |
| `TopEnablePull` | bool | true | On (1), Off (0) | Enable internal pull resistor for top trigger. Automatically selects `INPUT_PULLUP` (LOW-active) or `INPUT_PULLDOWN` (HIGH-active). Set to Off when using an external voltage divider. |
| `BottomEnablePull` | bool | true | On (1), Off (0) | Enable internal pull resistor for bottom trigger. |
| `ExtendReversePauseTimeOnTopTrigger` | bool | true | true, false | When On, a top trigger during the all-lit phase resets the pause timer. |
| `ExtendReversePauseTimeOnBtmTrigger` | bool | true | true, false | When On, a bottom trigger during the all-lit phase resets the pause timer. |

### LDR Sensor

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `Ldrpin` | int8_t | -1 | -1 or valid GPIO | Analog input pin for LDR. Use `-1` to disable. |
| `LightLevelThreshold` | uint16_t | 175 | 0–4095 | Light level threshold for dark detection. Clamped to ADC range. |
| `LightLevelHystUp` | uint16_t | 50 | 0–4095 | Hysteresis when light level rises. |
| `LightLevelHystDn` | uint16_t | 50 | 0–4095 | Hysteresis when light level drops. |
| `LightLevelStableBufLen` | uint8_t | 30 | 1–32 | Consecutive stable readings before accepting state change. |
| `LightLevelReadoutsPerSecond` | uint8_t | 10 | 1–100 | LDR sampling rate (Hz). |
| `LDRinvert` | bool | false | true, false | Invert ADC signal. Set to `true` when LDR is wired to GND (brighter = lower ADC value). |

### Timing

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `PauseBetweenStepsMs` | uint16_t | 0 | 0–30000 | Delay between lighting each step (ms). |
| `ReversePauseTimeMS` | uint16_t | 30000 | 0–65535 | Time all steps stay lit before reversing (ms). |
| `MaxInterruptSeries` | uint8_t | 100 | 0–255 | Max re-trigger events during all-lit phase before transitioning directly to idle. |
| `FadeUpTimeMs` | uint16_t | 300 | 0–60000 | Fade-in duration per step (ms). |
| `FadeDownTimeMs` | uint16_t | 300 | 0–60000 | Fade-out duration per step (ms). |
| `FadeAmbientOnOffTimeMs` | uint16_t | 800 | 0–60000 | Fade duration between fully off (0) and ambient level. Uses smoothstep easing. |

### Brightness Levels

| Key | Type | Default | Range | Description |
|-----|------|---------|-------|-------------|
| `AmbientLightLevel` | uint8_t | 8 | 0–255 | Brightness when in ambient/dark state. |
| `FullOnLevel` | uint8_t | 128 | 0–255 | Brightness when a step is fully lit. |
| `LightOffLevel` | uint8_t | 0 | 0–255 | Brightness when lights are off. |

---

## JSON API

### State

`{"StairLightPi":{"enabled":true|false,"InterruptCount":0}}`

Toggle the usermod on/off via `/json/state` or the Info tab button. `InterruptCount` is a runtime counter of re-trigger events during the all-lit phase.

---

## Updating from Upstream WLED

This branch contains custom changes on top of the official WLED firmware.
To pull new WLED updates while keeping your modifications:

```bash
git checkout main
git pull origin main
git checkout stairlightpi
git merge main
git push agedraged stairlightpi
```

If merge conflicts occur, resolve them, then `git add .` and `git commit`.

**Setup notes:**
- Remote `origin` points to the official WLED repo (fetch only — push is disabled).
- Remote `agedraged` points to your personal fork (default push target).
- Always work in the `stairlightpi` branch, keep `main` clean for upstream merges.

---

# StairLightPi Usermod (Deutsch)

Implementiert eine Treppenlicht-Zustandsmaschine für WLED. Steuert LED-Streifen über mehrere Treppenstufen, mit Trigger-Eingängen oben/unten (z.B. Lichtschranken, PIR-Sensoren) und Umgebungslichtsensor (LDR).

---

## WLED Voraussetzungen

- **Segment-Anzahl** MUSS der Anzahl der Treppenstufen entsprechen. Pro Stufe ein Segment in den LED-Einstellungen anlegen.
- **Segment-Reihenfolge**: Segment 0 MUSS die unterste (erste) Stufe sein, das letzte Segment die oberste. Segmente von unten nach oben sortieren.
- **Master-Schalter** MUSS auf ON sein.
- **Master-Helligkeit** MUSS größer als 0 sein.
- **Usermod aktiviert**: Das Usermod muss über die Config-Seite (`enabled`) oder den Info-Tab-Button aktiviert sein.
- **Overlay**: `handleOverlayDraw()` rendert die Stufen-Pixel automatisch — keine manuelle Overlay-Konfiguration nötig.
- **Animationsfarbe**: Die Animation verwendet die Primärfarbe (`colors[0]`) von Segment 0. Farbe über das WLED-Farbrad einstellen. Bei fehlenden Segmenten wird warmweiß verwendet.

---

## Konfigurationsparameter

### Trigger-Eingänge

| Key | Typ | Standard | Bereich | Beschreibung |
|-----|-----|----------|---------|-------------|
| `TopTriggerpin` | int8_t | -1 | -1 oder GPIO | Pin für oberen Sensor. `-1` deaktiviert. |
| `BottomTriggerpin` | int8_t | -1 | -1 oder GPIO | Pin für unteren Sensor. `-1` deaktiviert. |
| `TopTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Aktiver Pegel oberer Trigger. |
| `BottomTriggerActiveLevel` | int8_t | 0 | LOW (0), HIGH (1) | Aktiver Pegel unterer Trigger. |
| `TopTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Entprellzeit oberer Trigger (ms). Erhöhen bei Rauschen/Prellen. |
| `BottomTriggerDebounceMs` | uint16_t | 50 | 0–30000 | Entprellzeit unterer Trigger (ms). |
| `TopEnablePull` | bool | true | On (1), Off (0) | Internen Pull-Widerstand für oberen Trigger aktivieren. Automatisch `INPUT_PULLUP` (LOW-aktiv) oder `INPUT_PULLDOWN` (HIGH-aktiv). Auf Off stellen bei externem Spannungsteiler. |
| `BottomEnablePull` | bool | true | On (1), Off (0) | Internen Pull-Widerstand für unteren Trigger aktivieren. |
| `ExtendReversePauseTimeOnTopTrigger` | bool | true | true, false | Wenn On: oberer Trigger in der All-Lit-Phase setzt den Pausen-Timer zurück. |
| `ExtendReversePauseTimeOnBtmTrigger` | bool | true | true, false | Wenn On: unterer Trigger in der All-Lit-Phase setzt den Pausen-Timer zurück. |

### LDR-Sensor

| Key | Typ | Standard | Bereich | Beschreibung |
|-----|-----|----------|---------|-------------|
| `Ldrpin` | int8_t | -1 | -1 oder GPIO | Analog-Pin für LDR. `-1` deaktiviert. |
| `LightLevelThreshold` | uint16_t | 175 | 0–4095 | Helligkeitsschwelle für Dunkel-Erkennung. Auf ADC-Bereich begrenzt. |
| `LightLevelHystUp` | uint16_t | 50 | 0–4095 | Hysterese bei steigender Helligkeit. |
| `LightLevelHystDn` | uint16_t | 50 | 0–4095 | Hysterese bei fallender Helligkeit. |
| `LightLevelStableBufLen` | uint8_t | 30 | 1–32 | Aufeinanderfolgende stabile Messungen vor Zustandswechsel. |
| `LightLevelReadoutsPerSecond` | uint8_t | 10 | 1–100 | LDR-Messrate (Hz). |
| `LDRinvert` | bool | false | true, false | ADC-Signal invertieren. Auf `true` wenn LDR an GND (heller = niedriger ADC). |

### Timing

| Key | Typ | Standard | Bereich | Beschreibung |
|-----|-----|----------|---------|-------------|
| `PauseBetweenStepsMs` | uint16_t | 0 | 0–30000 | Verzögerung zwischen Stufen (ms). |
| `ReversePauseTimeMS` | uint16_t | 30000 | 0–65535 | Zeit die alle Stufen leuchten vor Rückwärts-Animation (ms). |
| `MaxInterruptSeries` | uint8_t | 100 | 0–255 | Max. Wiederholtrigger in der All-Lit-Phase vor direktem Übergang zu IDLE. |
| `FadeUpTimeMs` | uint16_t | 300 | 0–60000 | Einblendzeit pro Stufe (ms). |
| `FadeDownTimeMs` | uint16_t | 300 | 0–60000 | Ausblendzeit pro Stufe (ms). |
| `FadeAmbientOnOffTimeMs` | uint16_t | 800 | 0–60000 | Ein-/Ausblendzeit zwischen Aus (0) und Ambient-Level. Mit Smoothstep-Easing. |

### Helligkeitsstufen

| Key | Typ | Standard | Bereich | Beschreibung |
|-----|-----|----------|---------|-------------|
| `AmbientLightLevel` | uint8_t | 8 | 0–255 | Helligkeit im Ambient/Dark-Zustand. |
| `FullOnLevel` | uint8_t | 128 | 0–255 | Helligkeit wenn Stufe voll leuchtet. |
| `LightOffLevel` | uint8_t | 0 | 0–255 | Helligkeit wenn Licht aus. |

---

## JSON API

### State

`{"StairLightPi":{"enabled":true|false,"InterruptCount":0}}`

Usermod ein-/ausschalten über `/json/state` oder den Info-Tab-Button. `InterruptCount` zählt Wiederholtrigger in der All-Lit-Phase.

---

## Aktualisierung von Upstream WLED

Dieser Branch enthält eigene Änderungen auf Basis der offiziellen WLED-Firmware.
So holst du neue WLED-Updates, während deine Modifikationen erhalten bleiben:

```bash
git checkout main
git pull origin main
git checkout stairlightpi
git merge main
git push agedraged stairlightpi
```

Bei Merge-Konflikten: lösen, dann `git add .` und `git commit`.

**Hinweise:**
- Remote `origin` zeigt auf das offizielle WLED-Repo (nur fetch — push deaktiviert).
- Remote `agedraged` zeigt auf deinen persönlichen Fork (default push target).
- Immer im `stairlightpi`-Branch arbeiten, `main` sauber für Upstream-Merges halten.
