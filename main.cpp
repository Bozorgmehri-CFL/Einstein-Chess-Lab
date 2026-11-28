#include <cassert>
#include <iostream>
#include "EinsteinGame.h"

int main() {
    Game game;

    game.startGame();
    game.setPieceNumbers(Piece::Color::Red, new int[6]{1, 2, 3, 4, 5, 6});
    game.setPieceNumbers(Piece::Color::Blue, new int[6]{1, 3, 5, 2, 4, 6});
    game.rollDice();

    std::cout << "Current Player: " << (game.getCurrentPlayer() == Piece::Color::Red ? "Red" : "Blue") << std::endl;
    std::cout << "Dice Result: " << game.getDiceResult() << std::endl;

    game.getEligiblePieceNumbers(game.getCurrentPlayer(), game.getDiceResult(), new int[2], *(new int));
    if (game.makeMove(0, 0, 1, 1) || game.makeMove(0, 1, 1, 2) || game.makeMove(1, 0, 2, 1) || game.makeMove(1, 1, 2, 2) || game.makeMove(0, 2, 1, 2) || game.makeMove(2, 0, 2, 1))
    {
        std::cout << "Move made successfully." << std::endl;
    } else {
        std::cout << "Move failed." << std::endl;
    }

    game.rollDice();
    std::cout << "Current Player: " << (game.getCurrentPlayer() == Piece::Color::Red ? "Red" : "Blue") << std::endl;
    std::cout << "Dice Result: " << game.getDiceResult() << std::endl;
    return 0;
}
