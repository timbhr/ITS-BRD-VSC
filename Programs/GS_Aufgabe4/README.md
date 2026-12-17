# GSP Praktikumsaufgabe 4 – 1-Wire-Temperaturmessung

Tim Behrens, Nishan Khatiwada – Dezember 2026

Das ITS-Board ist Master eines 1-Wire-Busses (PD0 Datenleitung, Open-Drain;
PD1 Push-Pull 1 über 3,3 kΩ als Pull-up). Die Temperatursensoren DS18B20
(Family Code 0x28) und DS18S20 (Family Code 0x10) werden parasitär versorgt.
Das Programm sucht in jedem Zyklus alle Sensoren am Bus (Search ROM), startet
eine gemeinsame Messung (Skip ROM + Convert T, 750 ms starker Pull-up), liest
jeden Sensor einzeln aus (Match ROM + Read Scratchpad) und zeigt ROM-ID und
Temperatur auf dem LCD an.

Modulkonzept: `Docs/GSP_Aufgabe4_Modulkonzept.drawio`

## Testfälle

Spalte „Ergebnis“ wird beim Test am Board ausgefüllt (OK / Fehler + Notiz).

### Einzelfunktionen (ohne Sensoren nachrechenbar)

| Nr. | Funktion | Eingabe | Erwartetes Ergebnis | Ergebnis |
|-----|----------|---------|---------------------|----------|
| T1 | `crc8_check` | ROM-ID aus AN27: `02 1C B8 01 00 00 00 A2` | `true` | |
| T2 | `crc8_check` | dieselbe ID, ein Bit verändert: `02 1C B8 00 00 00 00 A2` | `false` | |
| T3 | `crc8_check` | `NULL` bzw. Länge 0 | `false` | |
| T4 | `ds_conv_b20` | Scratchpad Byte 0/1 = `0x91 0x01` (0x0191) | 25,0625 °C | |
| T5 | `ds_conv_b20` | `0x5E 0xFF` (0xFF5E) | −10,125 °C | |
| T6 | `ds_conv_b20` | `0x00 0x00` | 0,0 °C | |
| T7 | `ds_conv_s20` | 0x0033, COUNT_REMAIN = 8, COUNT_PER_C = 16 | 25,25 °C | |
| T8 | `ds_conv_s20` | 0xFFFF, COUNT_REMAIN = 4, COUNT_PER_C = 16 | −0,5 °C | |
| T9 | `ds_read_temp` | DS18S20 mit COUNT_PER_C = 0 | `DS_ERR_INVALID_SCRATCHPAD` | |
| T10 | `ds_read_temp` | ROM-ID mit Family Code ≠ 0x28 / 0x10 | `DS_ERR_UNKNOWN_FAMILY` | |
| T11 | `ow_search_all` | `ids = NULL` oder `max_count = 0` | `OW_ERR_INVALID_ARG` | |

### Am Board

| Nr. | Aufbau / Aktion | Erwartetes Ergebnis | Ergebnis |
|-----|-----------------|---------------------|----------|
| B1 | kein Sensor angeschlossen | „Error: No sensors found“, Programm läuft weiter | |
| B2 | ein DS18B20 | ROM-ID beginnt mit `28`, Temperatur ≈ Raumtemperatur | |
| B3 | ein DS18S20 | ROM-ID beginnt mit `10`, Temperatur ≈ Raumtemperatur | |
| B4 | zwei bzw. vier Sensoren gemischt | alle IDs verschieden, jede mit plausibler Temperatur, je 3 Zeilen pro Sensor | |
| B5 | fünf Sensoren | genau 4 Sensoren werden angezeigt (`MAX_SENSORS`), kein Absturz | |
| B6 | Sensor mit Kältespray / Kühlakku abkühlen | Temperatur dieses Sensors sinkt deutlich, andere bleiben gleich | |
| B7 | Sensor mit warmem Löffel erwärmen | Temperatur dieses Sensors steigt deutlich | |
| B8 | negative Temperatur (Kältespray) | Wert mit Minuszeichen, plausibel | |
| B9 | Sensor im Betrieb abziehen | Display wird gelöscht, nur noch die übrigen Sensoren werden angezeigt | |
| B10 | Sensor im Betrieb wieder anstecken | Sensor erscheint spätestens im nächsten Zyklus wieder | |
| B11 | alle Sensoren im Betrieb abziehen | „No sensors found“; nach dem Anstecken wieder normale Anzeige ohne Reste der Fehlermeldung | |
| B12 | Sensor während der Suche mehrmals schnell an-/abstecken | ggf. kurz „Search CRC failed“, im nächsten Zyklus wieder normale Anzeige | |
| B13 | Temperatur wechselt von zweistellig auf einstellig (z. B. 10,50 → 9,50) | keine Zeichenreste der alten Zahl auf dem Display | |
| B14 | ROM-ID mit Read ROM (nur ein Sensor) mit ID aus der Suche vergleichen | beide IDs identisch, CRC gültig | |

### Codequalität

| Nr. | Prüfung | Erwartetes Ergebnis | Ergebnis |
|-----|---------|---------------------|----------|
| Q1 | Build in VS Code | keine Fehler, keine Warnungen | |
| Q2 | `lint_all.py` (clang-tidy) | `clang_tidy_result.txt` leer | |
