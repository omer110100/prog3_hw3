#pragma once
#include "Player.hpp"

class AiPlayer : public Player {
private:
    int getRandomCoordinate() const;

public:
    explicit AiPlayer(const char* name);

    void placeAllShips() override;
    void makeMove(Player* opponent) override;
};
