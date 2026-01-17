#include "Player.hpp"
#include <cstring>
#include <iostream>
#include <new>

static char* dupCStringP(const char* s) {
    if (!s) s = "";
    const std::size_t n = std::strlen(s);
    char* p = new (std::nothrow) char[n + 1];
    if (!p) return nullptr;
    std::memcpy(p, s, n + 1);
    return p;
}

Player::Player(const char* name)
    : playerName(nullptr), ships{nullptr, nullptr, nullptr, nullptr, nullptr}, grid()
{
    playerName = dupCStringP(name);
    if (!playerName) playerName = dupCStringP("Player");

    for (int r = 0; r < 10; ++r)
        for (int c = 0; c < 10; ++c)
            shipAt[r][c] = nullptr;

    initFleet();
}

Player::~Player() {
    clearFleet();
    delete[] playerName;
    playerName = nullptr;
}

void Player::initFleet() {
    ships[0] = new Carrier();
    ships[1] = new Battleship();
    ships[2] = new Cruiser();
    ships[3] = new Submarine();
    ships[4] = new Destroyer();
}

void Player::clearFleet() {
    for (Ship*& s : ships) {
        delete s;
        s = nullptr;
    }
}

bool Player::canPlace(int row, int col, int shipSize, bool horizontal) const {
    if (!grid.inBounds(row, col, shipSize, horizontal)) return false;

    for (int i = 0; i < shipSize; ++i) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;
        if (grid.getCell(r, c) == 'S') return false;
    }
    return true;
}

void Player::placeAndMap(Ship* ship, int row, int col, bool horizontal) {
    const int shipSize = ship->getSize();
    grid.placeShip(row, col, shipSize, horizontal, 'S');

    for (int i = 0; i < shipSize; ++i) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;
        shipAt[r][c] = ship;
    }
}

bool Player::alreadyTargeted(const Player* opponent, int row, int col) const {
    return opponent->wasTargeted(row, col);
}

bool Player::allShipsSunk() const {
    for (Ship* s : ships) {
        if (s && !s->isSunk()) return false;
    }
    return true;
}

void Player::printBoardsAfterMove(const Player* opponent) const {
    std::cout << "\n==============================\n";
    std::cout << "Move made by: " << playerName << "\n\n";

    std::cout << "== " << playerName << " own board (ships visible) ==\n";
    grid.print(std::cout, true);

    std::cout << "\n== " << playerName << " view of " << opponent->playerName
              << " (ships hidden) ==\n";
    opponent->grid.print(std::cout, false);

    std::cout << "==============================\n\n";
}

