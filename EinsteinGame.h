
#ifndef EINSTEINGAME_H
#define EINSTEINGAME_H

#include "EinsteinBoard.h"

class Game
{
public:
    enum class AssignmentStatus{NotSubmitted, Valid, Invalid};
    Game();
    
    void startGame();
    bool setPieceNumbers(Piece::Color color, const int numbers[]);

    Piece::Color getCurrentPlayer() const;

    void rollDice();
    bool hasRolledDice() const;
    int getDiceResult() const;
    
    void getEligiblePieceNumbers(Piece::Color color, int dice, int eligibleNumbers[], int& count) const;
    bool isLegalMove(int startrow, int startcol, int destinrow, int destincol) const;
    bool makeMove(int startrow, int startcol, int destinrow, int destincol);

    bool isGameOver() const;
    Piece::Color getWinner() const;

    const Board& getBoard() const;

private:
    Board board;
    
    Piece::Color currentPlayer = Piece::Color::Red;
    
    AssignmentStatus redAssignment = AssignmentStatus::NotSubmitted;
    AssignmentStatus blueAssignment = AssignmentStatus::NotSubmitted;
    
    void checkSetupResult();
    bool setupComplete = false;

    bool hasDiceRolled = false;
    int diceResult = 0;

    void switchPlayer();
    
    void checkVictory();
    bool gameOver = false;
    Piece::Color winner = Piece::Color::Red;
};

#endif
