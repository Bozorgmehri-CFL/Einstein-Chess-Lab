#include "EinsteinBoard.h"

Board::Board() 
    : squares{}, pieces{
        Piece(Piece::Color::Red, 0, 0),
        Piece(Piece::Color::Red, 0, 1),
        Piece(Piece::Color::Red, 1, 0),
        Piece(Piece::Color::Red, 0, 2),
        Piece(Piece::Color::Red, 1, 1),
        Piece(Piece::Color::Red, 2, 0),
        Piece(Piece::Color::Blue, 4, 4),
        Piece(Piece::Color::Blue, 4, 3),
        Piece(Piece::Color::Blue, 3, 4),
        Piece(Piece::Color::Blue, 4, 2),
        Piece(Piece::Color::Blue, 3, 3),
        Piece(Piece::Color::Blue, 2, 4),
    }
{
    initialize();
}

void Board::initialize() {
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 5; col++) {
            squares[row][col] = nullptr;
        }
    }
    pieces[0].setCol(0); pieces[0].setRow(0);
    pieces[1].setCol(1); pieces[1].setRow(0);  
    pieces[2].setCol(0); pieces[2].setRow(1);
    pieces[3].setCol(2); pieces[3].setRow(0);
    pieces[4].setCol(1); pieces[4].setRow(1);
    pieces[5].setCol(0); pieces[5].setRow(2);
    pieces[6].setCol(4); pieces[6].setRow(4);
    pieces[7].setCol(3); pieces[7].setRow(4);
    pieces[8].setCol(4); pieces[8].setRow(3);
    pieces[9].setCol(2); pieces[9].setRow(4);
    pieces[10].setCol(3); pieces[10].setRow(3);
    pieces[11].setCol(4); pieces[11].setRow(2);

    for (int i = 0; i < 12; i++) {
        pieces[i].revive();
        int row = pieces[i].getRow();
        int col = pieces[i].getCol();
        squares[row][col] = &pieces[i];
    }
    return;
}

const Piece* Board::getPieceAt(int piecerow, int piececol) const {
    if (piecerow < 0 || piecerow > 4 || piececol < 0 || piececol > 4) return nullptr;
    return squares[piecerow][piececol];
}

bool Board::movePiece(int startrow, int startcol, int destinrow, int destincol) {

    if (startrow < 0 || startrow > 4 || startcol < 0 || startcol > 4) return false;
    if (destinrow < 0 || destinrow > 4 || destincol < 0 || destincol > 4) return false;
    
    if (getPieceAt(startrow, startcol) == nullptr) return false;

    Piece* movingPiece = squares[startrow][startcol];

    if (movingPiece->isKilled() == true) return false;
    
    if (movingPiece->getColor() == Piece::Color::Red) {
        bool isRedMoveValid = false;
        if (destinrow - startrow == 1 && destincol - startcol == 1) isRedMoveValid = true;
        if (destinrow - startrow == 0 && destincol - startcol == 1) isRedMoveValid = true;
        if (destinrow - startrow == 1 && destincol - startcol == 0) isRedMoveValid = true;
        if (!isRedMoveValid) return false;
    }
    if (movingPiece->getColor() == Piece::Color::Blue) {
        bool isBlueMoveValid = false;
        if (destinrow - startrow == -1 && destincol - startcol == -1) isBlueMoveValid = true;
        if (destinrow - startrow == 0 && destincol - startcol == -1) isBlueMoveValid = true;
        if (destinrow - startrow == -1 && destincol - startcol == 0) isBlueMoveValid = true;
        if (!isBlueMoveValid) return false;
    }
    
    if (getPieceAt(destinrow, destincol) != nullptr) {
        if(!capturePiece(destinrow, destincol)) return false;
    }

    squares[startrow][startcol] = nullptr;

    movingPiece->setRow(destinrow);
    movingPiece->setCol(destincol);

    squares[destinrow][destincol] = movingPiece;
    return true;
}

Piece* Board::getPieceByNumber(Piece::Color color, int number) {
    if (color != Piece::Color::Red && color != Piece::Color::Blue) return nullptr;

    for (int i = 0; i < 12; i++) {
        if (pieces[i].getColor() == color && pieces[i].getNumber() == number && !pieces[i].isKilled()) {
            return &pieces[i];
        }
    }
    return nullptr;
}

const Piece* Board::getPieceByNumber(Piece::Color color, int number) const {
    if (color != Piece::Color::Red && color != Piece::Color::Blue) return nullptr;

    for (int i = 0; i < 12; i++) {
        if (pieces[i].getColor() == color && pieces[i].getNumber() == number && !pieces[i].isKilled()) {
            return &pieces[i];
        }
    }
    return nullptr;
}

bool Board::assignNumbers(Piece::Color color, const int numbers[]) {
    if (color != Piece::Color::Red && color != Piece::Color::Blue) return false;
    
    bool numbersAssigned[6] = {false, false, false, false, false, false};
    for (int i = 0; i < 6; i++) {
        if (numbers[i] < 1 || numbers[i] > 6) return false;
        if (numbersAssigned[numbers[i] - 1]) return false;
        if (color == Piece::Color::Red) {
            if (pieces[i].isNumberAssigned()) return false;
        } else {
            if (pieces[i + 6].isNumberAssigned()) return false;
        }
        numbersAssigned[numbers[i] - 1] = true;
    }

    for (int i = 0; i < 6; i++) {
        if (color == Piece::Color::Red) {
            if(!pieces[i].assignNumber(numbers[i])) return false;
        } else {
            if(!pieces[i + 6].assignNumber(numbers[i])) return false;
        }
    }
    return true;
}

bool Board::capturePiece(int killrow, int killcol) {
    if (killrow < 0 || killrow > 4 || killcol < 0 || killcol > 4) return false;
    if (getPieceAt(killrow, killcol) == nullptr) return false;

    Piece* victim = squares[killrow][killcol];

    victim->kill();
    squares[killrow][killcol] = nullptr;
    return true;
}