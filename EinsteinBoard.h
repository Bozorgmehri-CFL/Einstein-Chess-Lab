
#ifndef EINSTEINBOARD_H
#define EINSTEINBOARD_H

#include "EinsteinPiece.h"

class Board
{
public:

    Board();

    void initialize();

    const Piece *getPiece(int index) const;
    
    Piece* getPieceAt(int piecerow, int piececol);
    const Piece* getPieceAt(int piecerow, int piececol) const;

    bool isValidMove(int startrow, int startcol, int destinrow, int destincol) const;
    bool movePiece(int startrow, int startcol, int destinrow, int destincol);

    Piece* getPieceByNumber(Piece::Color color, int number);
    const Piece* getPieceByNumber(Piece::Color color, int number) const;
    
    bool assignNumbers(Piece::Color color, const int numbers[]);


private:
    Piece* squares[5][5];
    Piece pieces[12];
    
    bool capturePiece(int killrow, int killcol);
};

#endif