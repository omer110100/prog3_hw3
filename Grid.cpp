#include "Grid.hpp"
#include <iostream>

Grid::Grid() {
    for (int r = 0; r < 10; ++r)
        for (int c = 0; c < 10; ++c)
            cells[r][c] = '~';
}

bool Grid::inBounds(int row, int col, int shipSize, bool horizontal) const {
    if (row < 0 || row >= 10 || col < 0 || col >= 10) return false;
    if (shipSize <= 0) return false;
    if (horizontal) return col + shipSize - 1 < 10;
    return row + shipSize - 1 < 10;
}

bool Grid::isTileOccupied(int row, int col) const {
    if (row < 0 || row >= 10 || col < 0 || col >= 10) return true;
    // occupied if there is a ship OR already hit ship tile
    return (cells[row][col] == 'S' || cells[row][col] == 'X');
}

void Grid::placeShip(int row, int col, int shipSize, bool horizontal, char symbol) {
    if (!inBounds(row, col, shipSize, horizontal)) return;

    for (int i = 0; i < shipSize; ++i) {
        int r = horizontal ? row : row + i;
        int c = horizontal ? col + i : col;
        cells[r][c] = symbol;
    }
}

void Grid::markHit(int row, int col) {
    if (row < 0 || row >= 10 || col < 0 || col >= 10) return;
    cells[row][col] = 'X';
}

void Grid::markMiss(int row, int col) {
    if (row < 0 || row >= 10 || col < 0 || col >= 10) return;
    cells[row][col] = 'M';
}

char Grid::getCell(int row, int col) const {
    if (row < 0 || row >= 10 || col < 0 || col >= 10) return '?';
    return cells[row][col];
}

void Grid::print(std::ostream& out, bool revealShips) const {
    out << "   ";
    for (int c = 0; c < 10; ++c) out << c << ' ';
    out << '\n';

    for (int r = 0; r < 10; ++r) {
        out << r << "  ";
        for (int c = 0; c < 10; ++c) {
            char ch = cells[r][c];
            if (!revealShips && ch == 'S') ch = '~';
            out << ch << ' ';
        }
        out << '\n';
    }
}
