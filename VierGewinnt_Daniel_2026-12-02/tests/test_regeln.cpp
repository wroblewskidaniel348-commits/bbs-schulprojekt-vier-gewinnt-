// Einfache automatische Regeltests. assert prueft, ob die Bedingung wahr ist.
#include "Spielfeld.h"
#include "Spieler.h"
#include "Eingabe.h"
#include <cassert>
#include <iostream>
#include <cstring>

using namespace std;

int main() {
    Spielfeld feld;

    // Test 1: Groesse, ungueltige und volle Spalten.
    assert(feld.getReihen() == 6 && feld.getSpalten() == 7);
    assert(!feld.einwerfen(-1, 'X'));
    assert(!feld.einwerfen(7, 'X'));
    assert(!feld.einwerfen(0, '.'));
    for (int i = 0; i < 6; i++) {
        char symbol = i % 2 == 0 ? 'X' : 'O';
        assert(feld.einwerfen(0, symbol));
        assert(feld.getZelle(5 - i, 0) == symbol);
    }
    assert(!feld.einwerfen(0, 'O'));

    // Test 2: Vier waagerechte Steine und ihre Positionen.
    feld.leeren();
    for (int i = 0; i < 4; i++) {
        assert(feld.einwerfen(i, 'X'));
    }
    assert(feld.gewonnen('X'));
    int reihe[4], spalte[4];
    assert(feld.gewinnPositionen('X', reihe, spalte));
    for (int i = 0; i < 4; i++) {
        assert(reihe[i] == 5 && spalte[i] == i);
    }

    // Test 3: Vier senkrechte Steine.
    feld.leeren();
    for (int i = 0; i < 4; i++) {
        assert(feld.einwerfen(6, 'O'));
    }
    assert(feld.gewonnen('O'));

    // Test 4 und 5: Beide diagonalen Richtungen.
    for (int spiegel = 0; spiegel < 2; spiegel++) {
        feld.leeren();
        for (int i = 0; i < 4; i++) {
            int s = spiegel == 0 ? i : 6 - i;
            for (int j = 0; j < i; j++) {
                assert(feld.einwerfen(s, 'O'));
            }
            assert(feld.einwerfen(s, 'X'));
        }
        assert(feld.gewonnen('X'));
    }

    // Test 6: Eine Luecke darf keinen Sieg ausloesen.
    feld.leeren();
    assert(feld.einwerfen(0, 'X'));
    assert(feld.einwerfen(1, 'X'));
    assert(feld.einwerfen(3, 'X'));
    assert(feld.einwerfen(4, 'X'));
    assert(!feld.gewonnen('X'));
    assert(!feld.gewonnen('.'));
    assert(!feld.voll());

    // Test 7: Ein volles Brett ohne Gewinner ist ein Unentschieden.
    feld.leeren();
    for (int r = 0; r < 6; r++) {
        for (int s = 0; s < 7; s++) {
            char symbol = (s / 2 + r) % 2 == 0 ? 'O' : 'X';
            assert(feld.einwerfen(s, symbol));
        }
    }
    assert(feld.voll() && !feld.gewonnen('X') && !feld.gewonnen('O'));

    // Test 8: Namenspruefung und Getter.
    assert(!nameGueltig(""));
    assert(!nameGueltig("   "));
    assert(!nameGueltig(" Daniel"));
    assert(!nameGueltig("Daniel "));
    assert(nameGueltig("Daniel Mustermann"));
    Spieler spieler;
    spieler.setzen("Test", 'O');
    assert(strcmp(spieler.getName(), "Test") == 0);
    assert(spieler.getSymbol() == 'O');

    // Test 9: Groessere Bretter fuer drei und vier Mitspieler.
    feld.leeren(3);
    assert(feld.getReihen() == 8 && feld.getSpalten() == 9);
    feld.leeren(4);
    assert(feld.getReihen() == 10 && feld.getSpalten() == 11);
    for (int i = 0; i < 4; i++) {
        assert(feld.einwerfen(10, 'B'));
    }
    assert(feld.gewonnen('B'));

    cout << "Alle 9 Testgruppen bestanden.\n";
    return 0;
}
