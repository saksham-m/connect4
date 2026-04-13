#pragma once

#include <SFML/Graphics.hpp>
#include "board.h"
#include "player.h"

class GUIGame {
public:
    static constexpr float CELL_SIZE  = 90.f;
    static constexpr float HEADER_H   = 72.f;
    static constexpr float DISC_R     = 36.f;

    GUIGame(Player p1, Player p2);
    void run();

private:
    sf::RenderWindow m_window;
    sf::Font         m_font;
    Board            m_board;
    Player           m_players[2];
    int              m_currentIdx;
    int              m_hoverCol;   // -1 if mouse outside board
    bool             m_gameOver;
    int              m_winnerIdx;  // -1 = draw, 0/1 = player index

    void handleEvents();
    void render();
    void drawHeader();
    void drawBoard();

    void tryDrop(int col);
    void resetGame();

    sf::Color discColor(Disc d) const;
    int       colFromX(float x) const;
    Player&   currentPlayer();
    void      switchTurn();
};
