#pragma once
#include "Grid.hpp"
#include "Ship.hpp"

class Player {
protected:
    char* playerName;
    Ship* ships[5];
    Grid grid;

    // mapping to know which ship occupies each cell
    Ship* shipAt[10][10];

    void initFleet();
    void clearFleet();

    bool canPlace(int row, int col, int shipSize, bool horizontal) const;
    void placeAndMap(Ship* ship, int row, int col, bool horizontal);

    // helper: checks opponent board for X/M
    bool alreadyTargeted(const Player* opponent, int row, int col) const;

public:
    Player(const char* name);
    virtual ~Player();

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    virtual void placeAllShips() = 0;
    virtual void makeMove(Player* opponent) = 0;

    bool allShipsSunk() const;

    const char* getName() const { return playerName; }

    // ===== Public API to interact with this player's board safely =====
    char cellAt(int row, int col) const { return grid.getCell(row, col); }

    bool wasTargeted(int row, int col) const {
        char ch = grid.getCell(row, col);
        return ch == 'X' || ch == 'M';
    }

    void markHitAt(int row, int col) { grid.markHit(row, col); }
    void markMissAt(int row, int col) { grid.markMiss(row, col); }

    Ship* shipAtCell(int row, int col) const { return shipAt[row][col]; }

    void printBoardsAfterMove(const Player* opponent) const;

    const Grid& getGrid() const { return grid; }
};
