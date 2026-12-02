# Testnachweis – 02.12.2026

Erneute Prüfung nach der Ordnerpflege. GCC 14.2.0 unter Linux.

| Prüfung | Ergebnis |
| --- | --- |
| Hauptprogramm C++14 und C++17 | Bestanden, keine Warnungen |
| Regeltests C++14 und C++17 | Je 9/9 Testgruppen bestanden |
| Speichern und Laden | Bestanden |
| Sieg nach Laden und Highscore | Bestanden |
| Ungültige Menüeingabe und Beenden | Bestanden |
| VS-Code-JSON / Visual-Studio-XML | Parse-Prüfung bestanden |
| Quellcode, Header, Tests, Projektkonfiguration, Beispieldaten und archivierte Unterlagen | Bytegleich zur vorherigen Simple Edition |

Compileroptionen: `-Wall -Wextra -Wpedantic -Werror`. Konsolentest in einem separaten temporären Arbeitsordner, keine erzeugten Spielstände im Abgabepaket.

Frühere Prüfungen siehe [Änderungsnachweis](AENDERUNGEN_SIMPLE.md) und [historischer Testnachweis](archiv/TESTNACHWEIS.md).

Offen: tatsächlicher Start mit Windows/MSYS2 bzw. MSVC sowie persönliche Abnahme und Abgleich mit dem originalen Aufgabenblatt.
