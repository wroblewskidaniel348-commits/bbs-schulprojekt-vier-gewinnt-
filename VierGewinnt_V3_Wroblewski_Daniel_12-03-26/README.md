# Vier Gewinnt

Daniel Wroblewski | Programmiertechnik | Stand: 02.12.2026 | M4.1 BuildFix

Ein einfaches C++-Konsolenspiel fuer zwei bis vier Spieler. Vier gleiche Steine in einer Reihe ergeben einen Sieg.

## Funktionen (Meilenstein 4, 28.01.2027)

- Zwei bis vier Spieler mit eigenen Namen und Symbolen X, O, A, B.
- Dynamische Spielfelder: 6 x 7, 8 x 9 oder 10 x 11.
- Eingabepruefung, Spielerwechsel, Sieg und Unentschieden.
- Spiel pausieren, speichern, laden und fortsetzen.
- Highscore: Anzahl der Siege pro Name, absteigend sortiert.

## Start unter Windows (ohne PowerShell)

**Am einfachsten:** ZIP vollstaendig entpacken und `START.bat` doppelklicken.
Der Start baut das ganze Spiel und oeffnet es direkt. GCC muss installiert sein.
Der Build sucht GCC im PATH und in typischen MSYS2-Installationsordnern.

**In VS Code:**

1. Den Ordner mit `README.md`, `src`, `include` und `.vscode` oeffnen (Datei > Ordner oeffnen).
2. Die Erweiterung **C/C++** von Microsoft installieren.
3. Links **Ausfuehren und Debuggen** oeffnen (`Strg + Umschalt + D`).
4. **Vier Gewinnt - gesamtes Projekt (F5)** auswaehlen und F5 druecken.
5. Alternativ `Strg + Umschalt + P` > **Tasks: Run Task** > **Spiel starten**.

F5 benoetigt zusaetzlich GDB im Windows-PATH. Falls GDB fehlt, funktioniert der Doppelklickstart ohne Debugger. Nicht die automatisch erzeugte Option "aktive Datei kompilieren" verwenden. Die Build-Aufgabe kompiliert immer alle fuenf CPP-Dateien; egal welche Datei gerade geoeffnet ist.

[Start, Fehlerbehebung und GitHub](docs/START_UND_GITHUB.md)

## Bedienung

1 = neues Spiel, 2 = fortsetzen, 3 = speichern, 4 = laden, 5 = Highscore, 0 = beenden. Im Spiel eine Spaltennummer eingeben; 0 bringt dich ins Menue, ohne die Partie zu beenden. Zum Speichern zuerst ins Menue zurueckkehren und 3 waehlen. Es gibt einen lokalen Speicherplatz.

`spielstand.txt` und `highscore.txt` entstehen im Projektordner und werden von Git ignoriert. Neues Speicherformat VG2; alte VG1-Spielstaende der urspruenglichen Version werden nicht geladen. Keine persoenlichen Namen in Git einchecken.

## Ordner

- `src/`, `include/`: C++-Quellcode und Header
- `tests/`: Regel- und Konsolentests
- `.vscode/`: JSON-Konfigurationen (kein JSON-Paket erforderlich)
- `.github/workflows/`: Build und Tests auf GitHub
- `docs/`: [Meilensteine](docs/MEILENSTEIN.md), [Product Backlog](docs/PRODUCT_BACKLOG.md), [Code erklaeren](docs/CODE_ERKLAEREN.md), [Demo](docs/DEMO.md), [Testnachweis](docs/TESTNACHWEIS.md), [KI-Protokoll](docs/KI_PROTOKOLL.md)

KI-Unterstuetzung dokumentiert. Technische Tests unter Linux bestanden; Windows-/GitHub-Abnahme und schulische Vorfuehrung stehen noch aus. Die Februar-Abschlussunterlagen sind nicht Teil dieser Fassung.
