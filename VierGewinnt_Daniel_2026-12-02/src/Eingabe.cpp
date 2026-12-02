// Projekt: Vier Gewinnt | Daniel Wroblewski | KI-Unterstuetzung dokumentiert in docs/KI_Protokoll.md
#include "Eingabe.h"
#include <iostream>

using namespace std;

// Liest eine komplette Zeile und entfernt zu lange Eingaben.
bool zeileLesen(char text[], int groesse) {
    while (true) {
        cin.getline(text, groesse);
        if (!cin.fail()) return true;
        if (cin.eof()) return false;
        cin.clear();
        // Den Rest einer zu langen Zeile entfernen, damit er keine neue Eingabe wird.
        char rest;
        while (cin.get(rest) && rest != '\n') {}
        if (cin.eof()) return false;
        cout << "Eingabe zu lang. Bitte erneut: ";
    }
}

// Nur Ziffern akzeptieren und den erlaubten Zahlenbereich pruefen.
bool zahlLesen(const char frage[], int minimum, int maximum, int& ergebnis) {
    char text[80];
    while (true) {
        cout << frage;
        if (!zeileLesen(text, 80)) return false;
        int wert = 0;
        bool ok = text[0] != '\0';
        for (int i = 0; text[i] != '\0'; i++) {
            if (text[i] < '0' || text[i] > '9') {
                ok = false;
                break;
            }
            int ziffer = text[i] - '0';
            // Vor der Multiplikation pruefen: verhindert auch einen int-Ueberlauf.
            if (wert > maximum / 10 || (wert == maximum / 10 && ziffer > maximum % 10)) {
                ok = false;
                break;
            }
            wert = wert * 10 + ziffer;
        }
        if (ok && wert >= minimum && wert <= maximum) {
            ergebnis = wert;
            return true;
        }
        cout << "Ungueltige Eingabe. Erlaubt: " << minimum << " bis " << maximum << ".\n";
    }
}

// Namen muessen Inhalt haben und duerfen keine Rand-Leerzeichen enthalten.
bool nameGueltig(const char text[]) {
    bool inhalt = false;
    int i = 0;
    for (; text[i] != '\0'; i++) {
        if (i >= 40 || static_cast<unsigned char>(text[i]) < 32) return false;
        if (text[i] != ' ') inhalt = true;
    }
    return inhalt && text[0] != ' ' && text[i-1] != ' ';
}
