#pragma once
#include "Player.hpp"

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(const char* name);

    void placeAllShips() override;
    void makeMove(Player* opponent) override;
};
