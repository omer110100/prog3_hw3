#include "Game.hpp"
#include "HumanPlayer.hpp"
#include "AiPlayer.hpp"

#include <ctime>
#include <cstdlib>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Player* p1 = new HumanPlayer("You");
    Player* p2 = new AiPlayer("Computer");

    Game game(p1, p2);
    game.setup();
    game.start();

    delete p1;
    delete p2;

    return 0;
}
