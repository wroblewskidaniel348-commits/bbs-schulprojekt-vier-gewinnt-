#include "Spielfeld.h"
#include <iostream>
#include <iomanip>
using namespace std;

Spielfeld::Spielfeld() {
    reihen = 6;
    spalten = 7;
    // Speicher fuer 6 * 7 Spielsteine reservieren.
    feld = new char[reihen * spalten];
    leeren();
}

Spielfeld::~Spielfeld() {
    // Reservierten Speicher wieder freigeben.
    delete[] feld;
}

void Spielfeld::groesseSetzen(int anzahl) {
    if (anzahl < 2 || anzahl > 4) return;
    int neueReihen = 6 + 2 * (anzahl - 2);
    int neueSpalten = 7 + 2 * (anzahl - 2);
    // Erst neuen Speicher reservieren, dann den alten freigeben.
    char* neu = new char[neueReihen * neueSpalten];
    delete[] feld;
    feld = neu;
    reihen = neueReihen;
    spalten = neueSpalten;
    leeren();
}

int Spielfeld::index(int reihe, int spalte) const {
    // Aus Reihe und Spalte wird die Position im Array berechnet.
    return reihe * spalten + spalte;
}

void Spielfeld::leeren() {
    for (int i = 0; i < reihen * spalten; i++) {
        feld[i] = '.';
    }
}

void Spielfeld::anzeigen() const {
    cout << "\n";
    for (int r = 0; r < reihen; r++) {
        for (int s = 0; s < spalten; s++) {
            cout << "| " << feld[index(r, s)] << " ";
        }
        cout << "|\n";
    }
    for (int s = 1; s <= spalten; s++) {
        cout << setw(3) << s << " ";
    }
    cout << "\n\n";
}

bool Spielfeld::einwerfen(int spalte, char symbol) {
    if (spalte < 0 || spalte >= spalten || (symbol != 'X' && symbol != 'O' && symbol != 'A' && symbol != 'B')) {
        return false;
    }
    // Von unten nach oben nach einem freien Platz suchen.
    for (int r = reihen - 1; r >= 0; r--) {
        if (feld[index(r, spalte)] == '.') {
            feld[index(r, spalte)] = symbol;
            return true;
        }
    }
    return false; // Die Spalte ist voll.
}

char Spielfeld::getZelle(int reihe, int spalte) const {
    if (reihe < 0 || reihe >= reihen || spalte < 0 || spalte >= spalten) {
        return '?';
    }
    return feld[index(reihe, spalte)];
}

int Spielfeld::getReihen() const {
    return reihen;
}

int Spielfeld::getSpalten() const {
    return spalten;
}


bool Spielfeld::gewonnen(char symbol) const {
    if (symbol != 'X' && symbol != 'O' && symbol != 'A' && symbol != 'B') {
        return false;
    }
    for (int r = 0; r < reihen; r++) {
        for (int s = 0; s < spalten; s++) {
            if (getZelle(r, s) != symbol) {
                continue;
            }
            // Waagerecht nach rechts.
            if (s + 3 < spalten && getZelle(r, s+1) == symbol &&
                getZelle(r, s+2) == symbol && getZelle(r, s+3) == symbol) {
                return true;
            }
            // Senkrecht nach unten.
            if (r + 3 < reihen && getZelle(r+1, s) == symbol &&
                getZelle(r+2, s) == symbol && getZelle(r+3, s) == symbol) {
                return true;
            }
            // Diagonal nach unten rechts.
            if (r + 3 < reihen && s + 3 < spalten &&
                getZelle(r+1, s+1) == symbol && getZelle(r+2, s+2) == symbol &&
                getZelle(r+3, s+3) == symbol) {
                return true;
            }
            // Diagonal nach unten links.
            if (r + 3 < reihen && s - 3 >= 0 &&
                getZelle(r+1, s-1) == symbol && getZelle(r+2, s-2) == symbol &&
                getZelle(r+3, s-3) == symbol) {
                return true;
            }
        }
    }
    return false;
}

bool Spielfeld::voll() const {
    // Wenn die oberste Reihe voll ist, sind alle Spalten voll.
    for (int s = 0; s < spalten; s++) {
        if (getZelle(0, s) == '.') {
            return false;
        }
    }
    return true;
}
