
#ifndef EINSTEINGAME_H
#define EINSTEINGAME_H

#include "EinsteinBoard.h"

class Game
{
public:
    Game();
    
    void startGame();

    Piece::Color getCurrentPlayer() const;

    void rollDice();
    bool hasRolledDice() const;
    int getDiceResult() const;
    
    void getEligiblePieceNumbers(Piece::Color color, int dice, int eligibleNumbers[], int& count) const;
    bool makeMove(int startrow, int startcol, int destinrow, int destincol);

    bool isGameOver() const;
    Piece::Color getWinner() const;

    const Board& getBoard() const;

private:
    Board board;
    
    Piece::Color currentPlayer = Piece::Color::Red;
    
    bool hasDiceRolled = false;
    int diceResult = 0;

    void switchPlayer();
    
    bool gameOver = false;
    Piece::Color winner = Piece::Color::Red;
};

#endif
