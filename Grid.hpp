#pragma once
#include <iosfwd>

class Grid {
private:
    char cells[10][10];

public:
    Grid();

    bool inBounds(int row, int col, int shipSize, bool horizontal) const;
    bool isTileOccupied(int row, int col) const;

    void placeShip(int row, int col, int shipSize, bool horizontal, char symbol = 'S');

    void markHit(int row, int col);
    void markMiss(int row, int col);

    char getCell(int row, int col) const;

    void print(std::ostream& out, bool revealShips) const;
};
