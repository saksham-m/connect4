#pragma once

#include "board.h"
#include "player.h"

class Game {
public:
    Game(Player player1, Player player2);

    void run();

private:
    Board m_board;
    Player m_players[2];
    int m_currentIdx;

    Player& currentPlayer();
    void switchTurn();

    // Prompt current player for a valid column (1-indexed input).
    // Returns 0-indexed column.
    int promptColumn() const;
};
