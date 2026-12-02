#include "Spieler.h"
using namespace std;

Spieler::Spieler() {
    name = "Spieler";
    symbol = 'X';
}

Spieler::Spieler(string name, char symbol) {
    // this unterscheidet das Attribut vom gleichnamigen Parameter.
    this->name = name;
    this->symbol = symbol;
}

void Spieler::setName(string neuerName) {
    name = neuerName;
}

string Spieler::getName() const {
    return name;
}

char Spieler::getSymbol() const {
    return symbol;
}
