# Konsolenmenue – kurz erklaert

Das Hauptmenue wurde nur optisch verbessert. Die acht bisherigen Optionen (0 bis 7) und ihre Funktionen bleiben unveraendert.

- `cout` gibt den Text aus.
- `\n` erzeugt eine Leerzeile bzw. einen Zeilenumbruch.
- Die Zeichen `=` und `-` bilden einfache Trennlinien.
- Die Farben sind optionale Terminalfarben: Blau fuer den Titel, Grau fuer die Gruppen und Rot fuer "Spiel beenden".
- Unter Windows aktiviert eine kleine Funktion in `include/KonsolenDesign.h` die Terminalfarben. Falls das nicht klappt, bleibt der Text lesbar.
- Die aktuelle Spielerzahl und ob eine Partie laeuft, stehen direkt unter der Ueberschrift.

Es wurde nichts an den Spielregeln, der Gewinnpruefung oder den gespeicherten Spielstaenden geaendert. Die farbige Markierung der vier Gewinnzeichen bleibt erhalten.

Stand: 02.12.2026.
