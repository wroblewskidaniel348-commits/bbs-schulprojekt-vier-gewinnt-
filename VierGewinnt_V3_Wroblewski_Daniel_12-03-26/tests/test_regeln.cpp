#include "Spielfeld.h"
#include "Spieler.h"
#include <cassert>
#include <iostream>
using namespace std;

int main() {
    Spieler spieler("Anna", 'O');
    assert(spieler.getName() == "Anna" && spieler.getSymbol() == 'O');
    spieler.setName("Max");
    assert(spieler.getName() == "Max");
    Spielfeld feld;
    assert(feld.getReihen() == 6 && feld.getSpalten() == 7);
    assert(feld.getZelle(5, 0) == '.');
    assert(feld.getZelle(-1, 0) == '?');
    assert(!feld.einwerfen(-1, 'X') && !feld.einwerfen(7, 'X'));
    assert(!feld.einwerfen(0, '.'));
    for (int r = 5; r >= 0; r--) {
        char symbol = r % 2 == 0 ? 'X' : 'O';
        assert(feld.einwerfen(0, symbol));
        assert(feld.getZelle(r, 0) == symbol);
    }
    assert(!feld.einwerfen(0, 'X'));
    feld.leeren();
    for (int r = 0; r < 6; r++) {
        for (int s = 0; s < 7; s++) {
            assert(feld.getZelle(r, s) == '.');
        }
    }

    // Waagerecht und senkrecht.
    for (int s = 0; s < 4; s++) assert(feld.einwerfen(s, 'X'));
    assert(feld.gewonnen('X') && !feld.gewonnen('O'));
    feld.leeren();
    for (int i = 0; i < 4; i++) assert(feld.einwerfen(6, 'O'));
    assert(feld.gewonnen('O'));

    // Beide diagonalen Richtungen mit Stuetzsteinen.
    for (int richtung = 0; richtung < 2; richtung++) {
        feld.leeren();
        for (int i = 0; i < 4; i++) {
            int s = richtung == 0 ? i : 6 - i;
            for (int j = 0; j < i; j++) assert(feld.einwerfen(s, 'O'));
            assert(feld.einwerfen(s, 'X'));
        }
        assert(feld.gewonnen('X'));
    }
    feld.leeren();
    assert(feld.einwerfen(0, 'X') && feld.einwerfen(1, 'X'));
    assert(feld.einwerfen(3, 'X') && feld.einwerfen(4, 'X'));
    assert(!feld.gewonnen('X') && !feld.gewonnen('.') && !feld.voll());

    // Volles Spielfeld ohne vier gleiche Steine.
    feld.leeren();
    for (int r = 0; r < 6; r++) {
        for (int s = 0; s < 7; s++) {
            char symbol = (s / 2 + r) % 2 == 0 ? 'O' : 'X';
            assert(feld.einwerfen(s, symbol));
        }
    }
    assert(feld.voll() && !feld.gewonnen('X') && !feld.gewonnen('O'));

    // Skalierung und weitere Spielersymbole.
    for (int n = 2; n <= 4; n++) {
        feld.groesseSetzen(n);
        assert(feld.getReihen() == 6 + 2*(n-2));
        assert(feld.getSpalten() == 7 + 2*(n-2));
        assert(feld.getZelle(feld.getReihen()-1, feld.getSpalten()-1) == '.');
        assert(!feld.einwerfen(feld.getSpalten(), 'X'));
        for (char symbol : {'X', 'O', 'A', 'B'}) {
            feld.leeren();
            for (int i = 0; i < 4; i++) assert(feld.einwerfen(feld.getSpalten()-1, symbol));
            assert(feld.gewonnen(symbol));
            feld.leeren();
            for (int i = 0; i < 4; i++) assert(feld.einwerfen(i, symbol));
            assert(feld.gewonnen(symbol));
            for (int richtung = 0; richtung < 2; richtung++) {
                feld.leeren();
                for (int i = 0; i < 4; i++) {
                    int spalte = richtung == 0 ? i : feld.getSpalten()-1-i;
                    for (int j = 0; j < i; j++) assert(feld.einwerfen(spalte, symbol == 'O' ? 'X' : 'O'));
                    assert(feld.einwerfen(spalte, symbol));
                }
                assert(feld.gewonnen(symbol));
            }
        }
    }
    feld.groesseSetzen(2);
    assert(feld.getSpalten() == 7 && feld.getZelle(5, 6) == '.');
    cout << "Alle Regeltests bestanden.\n";
    return 0;
}
