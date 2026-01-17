#include "HumanPlayer.hpp"
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(const char* name) : Player(name) {}

static void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static bool readOrientation(bool& horizontalOut) {
    std::cout << "Orientation (H/V): ";
    char ch;
    if (!(std::cin >> ch)) return false;
    if (ch == 'H' || ch == 'h') { horizontalOut = true; return true; }
    if (ch == 'V' || ch == 'v') { horizontalOut = false; return true; }
    return false;
}

void HumanPlayer::placeAllShips() {
    std::cout << "\n" << getName() << ": place your ships on a 10x10 board (rows/cols 0-9)\n";

    for (int i = 0; i < 5; ++i) {
        Ship* ship = ships[i];

        while (true) {
            std::cout << "\nPlacing " << ship->getName() << " (size " << ship->getSize() << ")\n";
            std::cout << "Enter row col (e.g., 3 4): ";

            int row, col;
            if (!(std::cin >> row >> col)) {
                std::cout << "Invalid input. Try again.\n";
                clearBadInput();
                continue;
            }

            bool horizontal;
            if (!readOrientation(horizontal)) {
                std::cout << "Invalid orientation. Try again.\n";
                clearBadInput();
                continue;
            }

            if (!canPlace(row, col, ship->getSize(), horizontal)) {
                std::cout << "Cannot place there (out of bounds or overlap). Try again.\n";
                continue;
            }

            placeAndMap(ship, row, col, horizontal);
            std::cout << "Placed!\n";
            grid.print(std::cout, true);
            break;
        }
    }
}

void HumanPlayer::makeMove(Player* opponent) {
    std::cout << getName() << ": choose attack coordinates (row col): ";

    int row, col;
    while (true) {
        if (!(std::cin >> row >> col)) {
            std::cout << "Invalid input. Enter row col: ";
            clearBadInput();
            continue;
        }
        if (row < 0 || row >= 10 || col < 0 || col >= 10) {
            std::cout << "Out of bounds. Enter row col (0-9): ";
            continue;
        }
        if (opponent->wasTargeted(row, col)) {
            std::cout << "Already targeted. Choose another: ";
            continue;
        }
        break;
    }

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
