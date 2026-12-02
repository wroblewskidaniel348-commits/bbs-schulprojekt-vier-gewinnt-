# Simple Edition | Änderungs- und Prüfnachweis

Stand: 02.12.2026

## Was geändert wurde
- `using namespace std;` in den Implementierungsdateien mit Standardbibliothekszugriff und lokal in zwei Hilfsfunktionen des Konsolenheaders; keine globale Namespace-Direktive in einem Header. `std::` entfällt im C++-Code.
- Verständliche Einrückung, sprechendere Richtungsvariablen und Kommentare zur Gewinnprüfung, den Spielerwechseln, Arrays, Eingaben und Dateioperationen. Bestehende Klassen und Regeln bleiben erhalten.
- Namen und Zugverlauf werden beim Konstruktor vollständig initialisiert. Die Zahlenprüfung schützt vor Überlauf.
- Regeltests sind in neun nachvollziehbare Gruppen gegliedert und ergänzt.
- Ein einziger Projektordner; korrigierte VS-Code-Pfade; keine alten EXE-Dateien, kein .git-Verzeichnis und keine überholten Build-Fix-Skripte in der neuen ZIP. Bestehende Dokumentation im Ordner docs bleibt erhalten (außer den aktualisierten Markdown-Lern- und KI-Hinweisen). Beispieldateien haben LF-Zeilenenden für den Linux-Test; Inhalte unverändert.

## Nachweis
GCC 14.2 unter Linux, C++14 und C++17, `-Wall -Wextra -Wpedantic -Werror`:
- Hauptprogramm und Regeltests kompiliert.
- 9 Regeltestgruppen bestanden: Brett/Spalten/Schwerkraft, horizontal, vertikal, beide Diagonalen, Lücke, volles Brett ohne Sieg, Namen und Getter, größere Bretter.
- 10 Konsolenszenarien bestanden: Speichern, Laden und Sieg, Highscore-Update, Vier-Spieler-Beispieldatei, ungültiger Spielstand ohne Verlust der laufenden Partie, ungültige Zahleneingabe, volle Spalte, drei Spieler, defekter Highscore ohne Überschreiben, Eingabeende.
- Original und neue Version wurden jeweils kompiliert; die ursprünglichen Regeltests bestanden ebenfalls.
- VS-Code-JSON und Visual-Studio-XML strukturell geprüft. Kein realer Windows/MSYS2-/MSVC-Test und keine visuelle Prüfung der Windows-Konsole.

## Selbst erklären können
1. Warum ist `feld[10][11]` ein zweidimensionales Array? Welche Größe wird tatsächlich genutzt?
2. Warum läuft die Einwurfschleife von `reihen - 1` bis 0?
3. Warum muss bei einer Nutzereingabe von 1 die Arrayspalte 0 benutzt werden?
4. Wie werden die vier Gewinnrichtungen mit zwei Arrays dargestellt? Warum wird das vierte Feld vor dem Zugriff geprüft?
5. Warum kommt der Spielerwechsel erst nach einem erfolgreichen Zug und nach der Gewinnprüfung? Was macht `% anzahl`?
6. Warum wird beim Laden zuerst ein separates Spielobjekt verwendet? Was ist `ifstream`, was ist `ofstream`?
7. Warum gehört `using namespace std;` nicht global in einen Header?

## Persönliche Abnahme (offen)
- [ ] Projekt am Schul-PC bauen und starten.
- [ ] Zwei-Spieler-Partie vorführen; einen Sieg und eine ungültige Eingabe zeigen.
- [ ] Speichern/Laden und Highscore selbst testen.
- [ ] Drei Kommentare mit eigenen Worten erläutern und tatsächliche Erkenntnisse im KI-Protokoll ergänzen.
- [ ] Abgleich mit dem originalen Aufgabenblatt und den Bewertungskriterien des Lehrers; diese liegen in dieser ZIP nicht als eigenständiges Aufgabenblatt vor.

## Bewusst beibehalten
Datei- und Konsolenhilfsfunktionen bleiben robuster, aber etwas anspruchsvoller als die reine Spielmechanik. Das ursprüngliche Format VG1/VGS1 bleibt erhalten. Ein alter laufender Spielstand kann weiterhin erneut gespielt werden; Highscore ist eine lokale Rangliste und nicht manipulationssicher. Dateien mit Windows-Zeilenenden sind bei systemübergreifendem Laden unter Linux nicht ausdrücklich unterstützt. Keine weiteren Funktionen oder Bibliotheken eingeführt.

## Ordnerpflege am 02.12.2026
Die Haupt-README wurde gekürzt, frühere Unterlagen unverändert nach `docs/archiv/` verschoben und aktuelle Anleitungen aktualisiert. Der Ordner heißt `VierGewinnt_Daniel_2026-12-02`. Quellcode und Build-Konfiguration bleiben gegenüber der Simple Edition unverändert. Erneute Prüfung: `TESTNACHWEIS.md`.
