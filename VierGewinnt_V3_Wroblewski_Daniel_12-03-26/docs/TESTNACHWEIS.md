# Testnachweis M4 – 02.12.2026

Umgebung: Linux, GCC 14.2.0, C++17, Python 3 (nur Testautomation).

| Pruefung | Ergebnis |
| --- | --- |
| Kompilierung mit -Wall -Wextra -Wpedantic -Werror | Bestanden |
| Regeltests: vier Gewinnrichtungen, vier Symbole, alle Feldgroessen, Remis, volle Spalten | Bestanden |
| Konsolentests: Eingabefehler, doppelte Namen, Spielerwechsel, Spieler 3/4 gewinnen | Bestanden |
| Speichern/Laden fuer 2–4 Spieler, Neustart, Zugfolge und Spielfeld | Bestanden |
| Beschaedigte, fehlende und unmoegliche Spielstaende; aktuelle Partie bleibt erhalten | Bestanden |
| Highscore: mehrere Siege, Sortierung, Neustart, Remis, defekte Datei | Bestanden |
| UBSan: Regel- und Konsolentests | Bestanden |
| JSON-Syntax, Task-Verknuepfung und Dateipfade | Statisch geprueft |
| GitHub Actions | Befehle lokal getestet; echter GitHub-Lauf offen |
| Windows/VS Code, schulische Vorfuehrung | Offen |

## Wiederholen

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude src/main.cpp src/Spiel.cpp src/Spieler.cpp src/Spielfeld.cpp src/Dateien.cpp -o VierGewinnt
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/test_regeln.cpp src/Spieler.cpp src/Spielfeld.cpp -o Regeltests
./Regeltests
python3 tests/test_konsole.py
```

Windows: Ausgabe mit `.exe`, Start ` .\Regeltests.exe`, Konsolentest `python tests/test_konsole.py`. Tests verwenden einen temporaeren Ordner; eigene Spielstaende bleiben unberuehrt.

## Grenzen

Ein Speicherplatz, maximal 100 unterschiedliche Highscore-Namen, Dateiformat VG2 (alte VG1-Dateien inkompatibel). Kein Schutz gegen parallele Programminstanzen oder Stromausfall. Kein Nachweis fuer nicht vorgelegte Zusatzanforderungen ausserhalb der Checkliste.

## BuildFix M4.1 – 02.12.2026

- Alle C++-Quell-, Header- und Testdateien sind bytegleich mit M4.0.
- Linux-Build mit Warnungen als Fehler, Regeltests und Konsolentests erneut bestanden.
- JSON-Syntax, Task-Labels, EXE-Ziel, Quellpfade, README-Links und Windows-Workflow-YAML statisch geprueft.
- BUILD.bat und START.bat ergaenzt; Windows-Ausfuehrung und F5 noch nicht praktisch geprueft. Neuer Windows-CI-Job eingerichtet, aber noch nicht auf GitHub ausgefuehrt.
