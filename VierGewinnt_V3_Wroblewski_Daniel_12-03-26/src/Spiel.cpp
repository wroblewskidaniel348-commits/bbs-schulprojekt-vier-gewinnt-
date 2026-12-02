#include "Spiel.h"
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

Spiel::Spiel() {
    anzahl = 2;
    aktuell = 0;
    aktiv = false;
    zugzahl = 0;
}

bool Spiel::zahlLesen(int minimum, int maximum, int& zahl) {
    string eingabe;
    while (getline(cin, eingabe)) {
        // Ganze Zeile pruefen, damit auch Spalte 10 und 11 funktionieren.
        istringstream leser(eingabe);
        char rest;
        if (leser >> zahl && !(leser >> rest) && zahl >= minimum && zahl <= maximum) {
            return true;
        }
        cout << "Ungueltige Eingabe. Erlaubt: " << minimum << " bis " << maximum << ": ";
    }
    return false; // Eingabe beendet.
}

bool Spiel::nameGueltig(const string& name) const {
    return !name.empty() && name.length() <= 40 &&
        name.front() != ' ' && name.back() != ' ' &&
        name.find_first_of("\t\r\n") == string::npos &&
        name.find_first_not_of(' ') != string::npos;
}

bool Spiel::verwerfen() {
    if (!aktiv) return true;
    cout << "Laufende Partie verwerfen? (1 = Ja, 0 = Nein): ";
    int antwort;
    return zahlLesen(0, 1, antwort) && antwort == 1;
}

bool Spiel::neuesSpiel() {
    cout << "Anzahl Spieler (2 bis 4): ";
    int neu;
    if (!zahlLesen(2, 4, neu)) return false;
    const char symbole[4] = {'X', 'O', 'A', 'B'};
    Spieler neueSpieler[4];
    for (int i = 0; i < neu; i++) {
        while (true) {
            string name;
            cout << "Name Spieler " << i + 1 << ": ";
            if (!getline(cin, name)) return false;
            bool ok = nameGueltig(name);
            for (int j = 0; j < i; j++) {
                if (name == neueSpieler[j].getName()) ok = false;
            }
            if (ok) {
                neueSpieler[i] = Spieler(name, symbole[i]);
                break;
            }
            cout << "Bitte einen eindeutigen Namen (1 bis 40 Bytes, ohne Rand-Leerzeichen).\n";
        }
    }
    anzahl = neu;
    for (int i = 0; i < anzahl; i++) spieler[i] = neueSpieler[i];
    feld.groesseSetzen(anzahl);
    aktuell = 0;
    zugzahl = 0;
    aktiv = true;
    return spielen();
}

void Spiel::starten() {
    while (true) {
        cout << "\n=== VIER GEWINNT ===\n";
        cout << "1 - Neues Spiel\n2 - Spiel fortsetzen\n3 - Spiel speichern\n"
             << "4 - Spiel laden\n5 - Highscore\n0 - Beenden\nAuswahl: ";
        int wahl;
        if (!zahlLesen(0, 5, wahl) || wahl == 0) return;
        if (wahl == 1) {
            if (verwerfen() && !neuesSpiel()) return;
        } else if (wahl == 2) {
            if (!aktiv) cout << "Keine laufende Partie.\n";
            else if (!spielen()) return;
        } else if (wahl == 3) {
            speichern();
        } else if (wahl == 4) {
            if (verwerfen() && laden() && !spielen()) return;
        } else if (wahl == 5) {
            highscore();
        }
    }
}

bool Spiel::spielen() {
    while (aktiv) {
        feld.anzeigen();
        cout << spieler[aktuell].getName() << " [" << spieler[aktuell].getSymbol()
             << "] ist am Zug.\nSpalte 1 bis " << feld.getSpalten() << " (0 = Menue): ";
        int spalte;
        if (!zahlLesen(0, feld.getSpalten(), spalte)) return false;
        if (spalte == 0) return true; // Partie bleibt erhalten.
        if (!feld.einwerfen(spalte - 1, spieler[aktuell].getSymbol())) {
            cout << "Spalte ist voll. Bitte erneut waehlen.\n";
            continue;
        }
        // Nur erfolgreiche Zuege werden gespeichert.
        zuege[zugzahl] = spalte - 1;
        zugzahl++;
        if (feld.gewonnen(spieler[aktuell].getSymbol())) {
            feld.anzeigen();
            cout << spieler[aktuell].getName() << " gewinnt!\n";
            aktiv = false;
            highscore(spieler[aktuell].getName());
        } else if (feld.voll()) {
            feld.anzeigen();
            cout << "Unentschieden.\n";
            aktiv = false;
        } else {
            // Nach dem letzten Spieler wieder bei Spieler 0 beginnen.
            aktuell = (aktuell + 1) % anzahl;
        }
    }
    return true;
}
