#include "EinsteinPiece.h"

Piece::Piece(Piece::Color c, int x, int y)
    : color(c), row(x), col(y)
{
}

Piece::Color Piece::getColor() const {return color;}
int Piece::getRow() const {return row;}
int Piece::getCol() const {return col;}
int Piece::getNumber() const {return number;}

void Piece::setRow(int r) {row = r;}
void Piece::setCol(int c) {col = c;}

bool Piece::assignNumber(int number) {
    if (this->number != -1)
        return false;

    if (number < 1 || number > 6)
        return false;

    this->number = number;
    return true;
}

bool Piece::isNumberAssigned() const {return number != -1;}

void Piece::kill() {
    isAlive = false;
    return;
}

bool Piece::isKilled() const {return !isAlive;}

void Piece::revive() {
    isAlive = true;
    number = -1;
    return;
}