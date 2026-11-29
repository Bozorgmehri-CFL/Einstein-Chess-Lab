#include <random>
#include "EinsteinGame.h"

Game::Game() : board() {
    currentPlayer = Piece::Color::Red;
    hasDiceRolled = false;
    diceResult = 0;
    gameOver = false;
    winner = Piece::Color::None;
    setupComplete = false;
    redAssignment = AssignmentStatus::NotSubmitted;
    blueAssignment = AssignmentStatus::NotSubmitted;
}

void Game::startGame() {
    board.initialize();
    currentPlayer = Piece::Color::Red;
    hasDiceRolled = false;
    diceResult = 0;
    gameOver = false;
    winner = Piece::Color::None;
    setupComplete = false;
    redAssignment = AssignmentStatus::NotSubmitted;
    blueAssignment = AssignmentStatus::NotSubmitted;
}

bool Game::setPieceNumbers(Piece::Color color, const int numbers[]) {
    if (color != Piece::Color::Red && color != Piece::Color::Blue) return false;

    if (color == Piece::Color::Red) {
        if (redAssignment != AssignmentStatus::NotSubmitted) return false;
    } else {
        if (blueAssignment != AssignmentStatus::NotSubmitted) return false;
    }

    bool appeared[7] = {};
    for (int i = 0; i < 6; ++i) {
        if (numbers[i] < 1 || numbers[i] > 6 || appeared[numbers[i]]) {
            if (color == Piece::Color::Red) {
                redAssignment = AssignmentStatus::Invalid;
                checkSetupResult();
                return false;
            } else {
                blueAssignment = AssignmentStatus::Invalid;
                checkSetupResult();
                return false;
            }
        }
        appeared[numbers[i]] = true;
    }

    if (!board.assignNumbers(color, numbers)) return false;

    if (color == Piece::Color::Red) {
        redAssignment = AssignmentStatus::Valid;
    } else if (color == Piece::Color::Blue) {
        blueAssignment = AssignmentStatus::Valid;
    }
    
    checkSetupResult();
    return true;
}

Piece::Color Game::getCurrentPlayer() const {
    return currentPlayer;
}

void Game::rollDice() {
    if (isGameOver() || hasDiceRolled || !setupComplete) return;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    diceResult = dis(gen);
    hasDiceRolled = true;
}

bool Game::hasRolledDice() const {
    return hasDiceRolled;
}

int Game::getDiceResult() const {
    return diceResult;
}

void Game::getEligiblePieceNumbers(Piece::Color color, int dice, int eligibleNumbers[], int& count) const {
    if (board.getPieceByNumber(color, dice) != nullptr) {
        eligibleNumbers[0] = dice;
        count = 1;
    } else {
        count = 0;
        for (int i = dice - 1; i >= 1; --i) {
            if (board.getPieceByNumber(color, i) != nullptr) {
                eligibleNumbers[0] = i;
                count++;
                break;
            }
        }
        for (int i = dice + 1; i <= 6; ++i) {
            if (board.getPieceByNumber(color, i) != nullptr) {
                eligibleNumbers[count] = i;
                count++;
                break;
            }
        }
    }
}

bool Game::isLegalMove(int startrow, int startcol, int destinrow, int destincol) const
{
    if (!setupComplete || isGameOver() || !hasRolledDice()) return false;

    const Piece* movingPiece = board.getPieceAt(startrow, startcol);

    if (movingPiece == nullptr || movingPiece->getColor() != currentPlayer) return false;

    int eligibleNumbers[2];
    int count = 0;

    getEligiblePieceNumbers(currentPlayer, diceResult, eligibleNumbers, count);

    bool isEligible = false;

    for (int i = 0; i < count; ++i) {
        if (movingPiece->getNumber() == eligibleNumbers[i]) {
            isEligible = true;
            break;
        }
    }

    if (!isEligible) return false;

    return board.isValidMove(startrow, startcol, destinrow, destincol);
}

bool Game::makeMove(int startrow, int startcol, int destinrow, int destincol)
{
    if (!isLegalMove(startrow, startcol, destinrow, destincol)) return false;

    if (!board.movePiece(startrow, startcol, destinrow, destincol)) return false;

    checkVictory();

    if (!isGameOver()) switchPlayer();

    return true;
}

bool Game::isGameOver() const {
    return gameOver;
}

Piece::Color Game::getWinner() const {
    return winner;
}

const Board& Game::getBoard() const {
    return board;
}

void Game::checkSetupResult() {
    if (redAssignment == AssignmentStatus::NotSubmitted || blueAssignment == AssignmentStatus::NotSubmitted) {
        return;
    }
    else {
        if (redAssignment == AssignmentStatus::Valid && blueAssignment == AssignmentStatus::Valid) {
            setupComplete = true;
        }
        else {
            if (redAssignment == AssignmentStatus::Invalid && blueAssignment == AssignmentStatus::Invalid) {
                gameOver = true;
                winner = Piece::Color::None;
            } else if (redAssignment == AssignmentStatus::Invalid) {
                gameOver = true;
                winner = Piece::Color::Blue;
            } else if (blueAssignment == AssignmentStatus::Invalid) {
                gameOver = true;
                winner = Piece::Color::Red;
            }
        }
    }
}

void Game::switchPlayer() {
    if (currentPlayer == Piece::Color::Red) {
        currentPlayer = Piece::Color::Blue;
    } else {
        currentPlayer = Piece::Color::Red;
    }
    hasDiceRolled = false;
    diceResult = 0;
}

void Game::checkVictory() {

    if(gameOver) return;

    bool redHasPieces = false;
    bool blueHasPieces = false;

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            Piece* piece = board.getPieceAt(row, col);
            if (piece != nullptr && !piece->isKilled()) {
                if (piece->getColor() == Piece::Color::Red) {
                    redHasPieces = true;
                } else if (piece->getColor() == Piece::Color::Blue) {
                    blueHasPieces = true;
                }
            }
        }
    }

    if (!redHasPieces || (board.getPieceAt(0, 0) != nullptr && board.getPieceAt(0, 0)->getColor() == Piece::Color::Blue)) {
        gameOver = true;
        winner = Piece::Color::Blue;
        return;
    } else if (!blueHasPieces || (board.getPieceAt(4, 4) != nullptr && board.getPieceAt(4, 4)->getColor() == Piece::Color::Red)) {
        gameOver = true;
        winner = Piece::Color::Red;
        return;
    }
}
