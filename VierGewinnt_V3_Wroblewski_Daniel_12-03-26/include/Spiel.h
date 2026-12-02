#ifndef SPIEL_H
#define SPIEL_H
#include "Spieler.h"
#include "Spielfeld.h"

class Spiel {
private:
    Spieler spieler[4];
    Spielfeld feld;
    int anzahl;
    int aktuell;
    bool aktiv;
    int zuege[110]; // Maximal 10 * 11 Spielzuege.
    int zugzahl;
    bool spielen();
    bool zahlLesen(int minimum, int maximum, int& zahl);
    bool neuesSpiel();
    bool verwerfen();
    bool nameGueltig(const std::string& name) const;
    void speichern() const;
    bool laden();
    void highscore(const std::string& sieger = "") const;
public:
    Spiel();
    void starten();
};
#endif
