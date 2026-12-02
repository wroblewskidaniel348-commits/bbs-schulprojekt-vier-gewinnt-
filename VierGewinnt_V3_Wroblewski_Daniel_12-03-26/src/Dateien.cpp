#include "Spiel.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <sstream>
using namespace std;

// Hilfsmethode: Erst eine temporaere Datei schreiben, dann umbenennen.
// filesystem (C++17) dient hier nur der sicheren Dateiverwaltung.
static bool dateiErsetzen(const string& pfad) {
    error_code fehler;
    filesystem::rename(pfad + ".tmp", pfad, fehler);
    return !fehler;
}

void Spiel::speichern() const {
    if (!aktiv) {
        cout << "Keine laufende Partie zu speichern.\n";
        return;
    }
    ofstream datei("spielstand.txt.tmp");
    datei << "VG2\n" << anzahl << ' ' << zugzahl << '\n';
    for (int i = 0; i < anzahl; i++) datei << spieler[i].getName() << '\n';
    // Das Spielfeld kann aus der Reihenfolge der Spalten rekonstruiert werden.
    for (int i = 0; i < zugzahl; i++) datei << zuege[i] << ' ';
    datei << '\n';
    datei.close();
    if (datei && dateiErsetzen("spielstand.txt")) cout << "Spiel gespeichert.\n";
    else cout << "Speichern fehlgeschlagen.\n";
}

bool Spiel::laden() {
    ifstream datei("spielstand.txt");
    if (!datei) {
        cout << "Spielstand nicht lesbar.\n";
        return false;
    }
    string version, zeile;
    int neueAnzahl = 0, neueZugzahl = 0;
    getline(datei, version);
    getline(datei, zeile);
    istringstream kopf(zeile);
    char extra;
    if (version != "VG2" || !(kopf >> neueAnzahl >> neueZugzahl) ||
        (kopf >> extra) || neueAnzahl < 2 || neueAnzahl > 4 ||
        neueZugzahl < 0 || neueZugzahl > 110) {
        cout << "Ungueltiger Spielstand.\n";
        return false;
    }
    const char symbole[4] = {'X', 'O', 'A', 'B'};
    Spieler neu[4];
    int neueZuege[110];
    Spielfeld probe;
    probe.groesseSetzen(neueAnzahl);
    // Zuerst alles in Hilfsvariablen pruefen, nicht die laufende Partie aendern.
    for (int i = 0; i < neueAnzahl; i++) {
        string name;
        if (!getline(datei, name) || !nameGueltig(name)) {
            cout << "Ungueltiger Spielstand.\n";
            return false;
        }
        for (int j = 0; j < i; j++) {
            if (neu[j].getName() == name) {
                cout << "Ungueltiger Spielstand.\n";
                return false;
            }
        }
        neu[i] = Spieler(name, symbole[i]);
    }
    for (int i = 0; i < neueZugzahl; i++) {
        char stein = symbole[i % neueAnzahl];
        if (!(datei >> neueZuege[i]) || !probe.einwerfen(neueZuege[i], stein) ||
            probe.gewonnen(stein) || probe.voll()) {
            cout << "Ungueltiger Spielstand.\n";
            return false;
        }
    }
    if (datei >> extra || datei.bad()) {
        cout << "Ungueltiger Spielstand.\n";
        return false;
    }
    // Erst nach erfolgreicher Pruefung die echten Spieldaten uebernehmen.
    feld.groesseSetzen(neueAnzahl);
    anzahl = neueAnzahl;
    zugzahl = neueZugzahl;
    for (int i = 0; i < anzahl; i++) spieler[i] = neu[i];
    for (int i = 0; i < zugzahl; i++) {
        zuege[i] = neueZuege[i];
        feld.einwerfen(zuege[i], symbole[i % anzahl]);
    }
    aktuell = zugzahl % anzahl;
    aktiv = true;
    cout << "Spiel geladen.\n";
    return true;
}

void Spiel::highscore(const string& sieger) const {
    struct Eintrag {
        string name;
        int siege;
    };
    Eintrag liste[100];
    int menge = 0;
    ifstream datei("highscore.txt");
    if (datei) {
        string version, zeile;
        getline(datei, version);
        getline(datei, zeile);
        istringstream kopf(zeile);
        char extra;
        bool ok = version == "VGS1" && (kopf >> menge) && !(kopf >> extra)
                  && menge >= 0 && menge <= 100;
        for (int i = 0; ok && i < menge; i++) {
            ok = static_cast<bool>(getline(datei, liste[i].name)) && nameGueltig(liste[i].name)
                 && static_cast<bool>(getline(datei, zeile));
            if (!ok) break;
            istringstream wert(zeile);
            ok = (wert >> liste[i].siege) && !(wert >> extra)
                 && liste[i].siege > 0 && liste[i].siege <= 1000000000;
            for (int j = 0; j < i; j++) if (liste[i].name == liste[j].name) ok = false;
        }
        if (!ok || (datei >> extra) || datei.bad()) {
            cout << "Highscore beschaedigt; nicht veraendert.\n";
            return;
        }
    } else {
        error_code fehler;
        if (filesystem::exists("highscore.txt", fehler) || fehler) {
            cout << "Highscore nicht lesbar.\n";
            return;
        }
    }
    datei.close();
    if (!sieger.empty()) {
        int pos = 0;
        while (pos < menge && liste[pos].name != sieger) pos++;
        if (pos == menge) {
            if (menge == 100) { cout << "Highscore voll.\n"; return; }
            liste[pos].name = sieger;
            liste[pos].siege = 0;
            menge++;
        }
        if (liste[pos].siege == 1000000000) { cout << "Sieggrenze erreicht.\n"; return; }
        liste[pos].siege++;
    }
    // Einfacher Auswahlsort: Die meisten Siege zuerst.
    for (int i = 0; i < menge; i++) {
        int bester = i;
        for (int j = i + 1; j < menge; j++) {
            if (liste[j].siege > liste[bester].siege ||
                (liste[j].siege == liste[bester].siege && liste[j].name < liste[bester].name)) bester = j;
        }
        Eintrag temp = liste[i];
        liste[i] = liste[bester];
        liste[bester] = temp;
    }
    if (!sieger.empty()) {
        ofstream aus("highscore.txt.tmp");
        aus << "VGS1\n" << menge << '\n';
        for (int i = 0; i < menge; i++) aus << liste[i].name << '\n' << liste[i].siege << '\n';
        aus.close();
        if (!aus || !dateiErsetzen("highscore.txt")) cout << "Highscore konnte nicht gespeichert werden.\n";
    }
    cout << "\nHIGHSCORE\n";
    if (menge == 0) cout << "Noch keine Siege.\n";
    for (int i = 0; i < menge; i++) cout << i + 1 << ". " << liste[i].name << ": " << liste[i].siege << '\n';
}
