// Daniel Wroblewski | Schnittstelle; Erklaerungen im Projektprotokoll
#ifndef SPIEL_H
#define SPIEL_H
#include "Spieler.h"
#include "Spielfeld.h"
class Spiel {
private:
    Spieler spieler[4];
    Spielfeld feld;
    int anzahl;  // Anzahl der Mitspieler (2 bis 4).
    int aktuell; // Index des Spielers, der am Zug ist.
    bool aktiv;
    bool namenGesetzt;
    int zuege[110]; // Maximal 10 * 11 Spielzuege.
    int zugzahl;
    bool namenEingeben();
    bool spielen();
    bool aenderungBestaetigen();
    void speichern();
    void laden();
    void highscore(const char sieger[]); // Leerer Text bedeutet nur anzeigen.
public:
    Spiel();
    void starten();
};
#endif
