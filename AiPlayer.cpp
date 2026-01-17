#include "AiPlayer.hpp"
#include <cstdlib>
#include <iostream>

AiPlayer::AiPlayer(const char* name) : Player(name) {}

int AiPlayer::getRandomCoordinate() const {
    return std::rand() % 10;
}

void AiPlayer::placeAllShips() {
    for (int i = 0; i < 5; ++i) {
        Ship* ship = ships[i];

        while (true) {
            const int row = getRandomCoordinate();
            const int col = getRandomCoordinate();
            const bool horizontal = (std::rand() % 2 == 0);

            if (!canPlace(row, col, ship->getSize(), horizontal)) continue;

            placeAndMap(ship, row, col, horizontal);
            break;
        }
    }
    std::cout << getName() << " placed ships.\n";
}

void AiPlayer::makeMove(Player* opponent) {
    int row, col;

    while (true) {
        row = getRandomCoordinate();
        col = getRandomCoordinate();
        if (!opponent->wasTargeted(row, col)) break;
    }

    std::cout << getName() << " attacks: " << row << " " << col << "\n";

    const char cell = opponent->cellAt(row, col);

    if (cell == 'S') {
        Ship* hitShip = opponent->shipAtCell(row, col);
        if (hitShip) hitShip->takeHit();

        opponent->markHitAt(row, col);

        if (hitShip && hitShip->isSunk()) {
            std::cout << hitShip->getName() << " is SUNK!\n";
        }
    } else {
        opponent->markMissAt(row, col);
        std::cout << "Miss!\n";
    }

    printBoardsAfterMove(opponent);
}
