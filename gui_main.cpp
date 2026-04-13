#include <iostream>
#include <string>
#include "gui_game.h"
#include "player.h"
#include "disc.h"

int main() {
    std::string name1, name2;
    std::cout << "Player 1 name (Red): ";
    std::cin >> name1;
    std::cout << "Player 2 name (Yellow): ";
    std::cin >> name2;

    GUIGame game(
        Player(name1, Disc::Red),
        Player(name2, Disc::Yellow)
    );
    game.run();

    return 0;
}
