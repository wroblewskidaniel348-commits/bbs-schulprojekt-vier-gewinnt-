#ifndef SPIELFELD_H
#define SPIELFELD_H

class Spielfeld {
private:
    int reihen;
    int spalten;
    char* feld; // Dynamisch reservierter Speicher.
    int index(int reihe, int spalte) const;

    // Keine flache Kopie des Speicherzeigers erlauben.
    Spielfeld(const Spielfeld&) = delete;
    Spielfeld& operator=(const Spielfeld&) = delete;
public:
    Spielfeld();
    ~Spielfeld();
    void groesseSetzen(int anzahl);
    void leeren();
    void anzeigen() const;
    bool einwerfen(int spalte, char symbol);
    char getZelle(int reihe, int spalte) const;
    int getReihen() const;
    int getSpalten() const;

    bool gewonnen(char symbol) const;
    bool voll() const;

};
#endif
