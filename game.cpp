#include "game.h"

#include <iostream>
#include <limits>

Game::Game(Player player1, Player player2)
    : m_players{std::move(player1), std::move(player2)}, m_currentIdx(0) {}

void Game::run() {
    m_board.reset();
    std::cout << "=== Connect 4 ===\n";
    std::cout << "R = " << m_players[0].name()
              << "   Y = " << m_players[1].name() << "\n";

    while (true) {
        m_board.display();

        Player& p = currentPlayer();
        int col = promptColumn();

        if (!m_board.dropDisc(col, p.disc())) {
            std::cout << "Column " << (col + 1) << " is full. Try again.\n";
            continue;
        }

        if (m_board.checkWin(p.disc())) {
            m_board.display();
            std::cout << p.name() << " wins!\n";
            return;
        }

        if (m_board.isFull()) {
            m_board.display();
            std::cout << "It's a draw!\n";
            return;
        }

        switchTurn();
    }
}

Player& Game::currentPlayer() {
    return m_players[m_currentIdx];
}

void Game::switchTurn() {
    m_currentIdx = 1 - m_currentIdx;
}

int Game::promptColumn() const {
    int col;
    while (true) {
        std::cout << m_players[m_currentIdx].name() << "'s turn. Choose column (1-"
                  << Board::COLS << "): ";

        if (std::cin >> col && col >= 1 && col <= Board::COLS) {
            return col - 1;  // convert to 0-indexed
        }

        std::cout << "Invalid input. Enter a number between 1 and " << Board::COLS << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
