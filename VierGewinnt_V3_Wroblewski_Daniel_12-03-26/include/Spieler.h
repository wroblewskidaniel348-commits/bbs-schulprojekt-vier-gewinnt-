#ifndef SPIELER_H
#define SPIELER_H
#include <string>

class Spieler {
private:
    std::string name;
    char symbol;
public:
    Spieler();
    Spieler(std::string name, char symbol);
    void setName(std::string neuerName);
    std::string getName() const;
    char getSymbol() const;
};
#endif
