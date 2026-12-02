# Vier Gewinnt

**Daniel Wroblewski | Programmiertechnik | Stand: 02.12.2026**

Ein einfaches Vier-Gewinnt-Spiel in C++ für zwei bis vier Spieler. Gespielt wird in der Konsole. Ziel ist es, vier eigene Spielsteine waagerecht, senkrecht oder diagonal in eine Reihe zu bringen.

## Funktionen

- Zwei bis vier Spieler mit eigenen Namen
- Gewinnprüfung und Unentschieden
- Spiel speichern, laden und fortsetzen
- Highscore und markierte Gewinnsteine

## Spiel starten

1. Projektordner vollständig entpacken.
2. `VierGewinnt.code-workspace` in VS Code öffnen.
3. Mit `Strg + Umschalt + B` kompilieren und mit `F5` starten.

Voraussetzung: Microsoft C/C++ und MSYS2 UCRT64 (GCC/GDB). Alternativ `VierGewinnt.sln` in Visual Studio mit C++-Desktopentwicklung (Toolset v145) öffnen und `Strg + F5` drücken.

[Ausführliche Startanleitung](START_HIER_VSCODE.md)

## Ordner

| Ordner | Inhalt |
| --- | --- |
| `src/` | C++-Quellcode mit `main.cpp` |
| `include/` | Header und Klassen |
| `data/` | Beispieldateien und lokale Spielstände |
| `tests/` | Regeltests |
| `docs/` | Dokumentation, Tests und KI-Protokoll |
| `docs/archiv/` | Frühere Unterlagen und Präsentationen |

## Dokumentation

[Übersicht](docs/README.md) · [Code erklären](docs/CODE_VERSTEHEN.md) · [Testnachweis](docs/TESTNACHWEIS.md) · [KI-Protokoll](docs/KI_Protokoll.md)

Das Projekt nutzt Klassen, Arrays, Schleifen und Dateioperationen. KI-Unterstützung ist dokumentiert. Die erneute technische Prüfung erfolgte unter Linux; die Windows-Abnahme ist noch offen.
