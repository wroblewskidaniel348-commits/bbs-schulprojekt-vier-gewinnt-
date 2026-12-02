# Code erklaeren – einfache Sprechhilfe

## Architektur

`main.cpp` erstellt ein Objekt der Klasse Spiel und ruft `starten()` auf.

- `Spiel` organisiert Menue, Namen, Zuege und Spielregeln. Es besitzt ein Spielfeld und bis zu vier Spieler.
- `Spieler` (Player) speichert Name und Symbol. Getter liefern Werte zurueck; Setter aendert den Namen. Der Parameterkonstruktor verwendet `this->`.
- `Spielfeld` (Board) verwaltet die Groesse, Steine und Gewinnpruefung. Der Destruktor gibt den Speicher mit `delete[]` frei. Kopieren ist gesperrt, damit nicht zwei Objekte denselben Speicher freigeben.
- `Dateien.cpp` implementiert drei Methoden der Klasse Spiel: speichern, laden und highscore. Keine weitere Klasse erforderlich.

## Wichtige Codeabschnitte

### Dynamische Speicherreservierung – Spielfeld.cpp

```cpp
char* neu = new char[neueReihen * neueSpalten];
delete[] feld;
feld = neu;
```
Das Array wird an die Spieleranzahl angepasst. Die Indexformel `reihe * spalten + spalte` wandelt zwei Koordinaten in eine Arrayposition um.

### Spielerwechsel – Spiel.cpp

```cpp
aktuell = (aktuell + 1) % anzahl;
```
Modulo liefert den Rest der Division. Bei vier Spielern lautet die Folge 0, 1, 2, 3, 0. Bei falscher Eingabe wird dieser Abschnitt nicht ausgefuehrt.

### Gewinnpruefung – Spielfeld.cpp

Vier einfache Richtungspruefungen: rechts, unten, diagonal rechts unten, diagonal links unten. Vor jedem Zugriff wird geprueft, ob die letzte Zelle im Feld liegt. Sieg wird vor Remis geprueft.

### Dateioperationen – Dateien.cpp

`ofstream` schreibt, `ifstream` liest. Die Datei VG2 speichert Anzahl, Namen und Spalten des Zugverlaufs. Laden spielt die Zuege in einem Hilfsfeld nach. Nur wenn alle Zuege gueltig sind, werden die echten Daten ersetzt. So bleiben die Partie und der naechste Spieler erhalten. `filesystem::rename` ersetzt die Zieldatei erst nach erfolgreichem Schreiben der temporaeren Datei (kleine C++17-Hilfsfunktion, Zusatzstoff; keine Stromausfallgarantie).

### Highscore – Dateien.cpp

Eine lokale `struct Eintrag` fasst Name und Siege zusammen. Ein Array mit 100 Eintraegen speichert die Rangliste. Eine Schleife sucht den Namen, erhoeht die Siege und eine zweite sortiert absteigend. Bei Gleichstand wird alphabetisch sortiert.

## Fragen und kurze Antworten

| Frage | Antwort |
| --- | --- |
| Wieso Header und CPP? | Header deklariert, CPP implementiert Methoden. |
| Wozu ein Konstruktor? | Initialisiert Attribute beim Erstellen eines Objekts. |
| Wozu ein Destruktor? | Gibt dynamischen Speicher beim Zerstoeren frei. |
| Wieso Modulo? | Automatischer Wechsel zurueck zum ersten Spieler. |
| Wieso ein Hilfsfeld beim Laden? | Kaputte Dateien duerfen die laufende Partie nicht veraendern. |
| Was macht istringstream? | Liest eine Zahl aus einer Textzeile und erkennt zusaetzliche Zeichen. |
| Wozu JSON? | VS Code konfiguriert Build/Debugger; das Spiel selbst ist C++. |
