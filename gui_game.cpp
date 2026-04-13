#include "gui_game.h"
#include <string>

static constexpr unsigned WIN_W = static_cast<unsigned>(Board::COLS * GUIGame::CELL_SIZE);
static constexpr unsigned WIN_H = static_cast<unsigned>(GUIGame::HEADER_H + Board::ROWS * GUIGame::CELL_SIZE);

GUIGame::GUIGame(Player p1, Player p2)
    : m_window(sf::VideoMode({WIN_W, WIN_H}), "Connect 4")
    , m_players{std::move(p1), std::move(p2)}
    , m_currentIdx(0)
    , m_hoverCol(-1)
    , m_gameOver(false)
    , m_winnerIdx(-1)
{
    m_window.setFramerateLimit(60);

    // Try common font paths (macOS, Linux)
    (void)(m_font.openFromFile("/System/Library/Fonts/Helvetica.ttc")     ||
           m_font.openFromFile("/Library/Fonts/Arial.ttf")                 ||
           m_font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"));
}

// ---------------------------------------------------------------------------
// Public
// ---------------------------------------------------------------------------

void GUIGame::run() {
    while (m_window.isOpen()) {
        handleEvents();
        render();
    }
}

// ---------------------------------------------------------------------------
// Events
// ---------------------------------------------------------------------------

void GUIGame::handleEvents() {
    while (const auto event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            m_window.close();

        if (const auto* e = event->getIf<sf::Event::MouseMoved>())
            m_hoverCol = colFromX(static_cast<float>(e->position.x));

        if (!m_gameOver) {
            if (const auto* e = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (e->button == sf::Mouse::Button::Left)
                    tryDrop(colFromX(static_cast<float>(e->position.x)));
            }
        } else {
            if (const auto* e = event->getIf<sf::Event::KeyPressed>()) {
                if (e->code == sf::Keyboard::Key::R)
                    resetGame();
            }
        }
    }
}

void GUIGame::tryDrop(int col) {
    if (col < 0) return;
    if (!m_board.dropDisc(col, currentPlayer().disc())) return;  // column full

    if (m_board.checkWin(currentPlayer().disc())) {
        m_winnerIdx = m_currentIdx;
        m_gameOver  = true;
    } else if (m_board.isFull()) {
        m_winnerIdx = -1;
        m_gameOver  = true;
    } else {
        switchTurn();
    }
}

void GUIGame::resetGame() {
    m_board.reset();
    m_currentIdx = 0;
    m_gameOver   = false;
    m_winnerIdx  = -1;
}

// ---------------------------------------------------------------------------
// Rendering
// ---------------------------------------------------------------------------

void GUIGame::render() {
    m_window.clear(sf::Color(20, 20, 20));
    drawHeader();
    drawBoard();
    m_window.display();
}

void GUIGame::drawHeader() {
    // Background bar
    sf::RectangleShape bar({static_cast<float>(WIN_W), HEADER_H});
    bar.setFillColor(sf::Color(15, 15, 15));
    m_window.draw(bar);

    // Hover preview disc (left side of header)
    if (!m_gameOver && m_hoverCol >= 0) {
        sf::CircleShape preview(DISC_R * 0.8f);
        sf::Color c = discColor(currentPlayer().disc());
        c.a = 180;
        preview.setFillColor(c);
        preview.setPosition({
            m_hoverCol * CELL_SIZE + (CELL_SIZE - DISC_R * 1.6f) / 2.f,
            (HEADER_H - DISC_R * 1.6f) / 2.f
        });
        m_window.draw(preview);
    }

    // Status text (right-aligned)
    std::string msg;
    sf::Color   textColor = sf::Color::White;
    if (m_gameOver) {
        msg = (m_winnerIdx >= 0)
            ? m_players[m_winnerIdx].name() + " wins!  Press R to play again"
            : "Draw!  Press R to play again";
    } else {
        msg       = currentPlayer().name() + "'s turn";
        textColor = discColor(currentPlayer().disc());
    }

    sf::Text text(m_font, msg, 20);
    text.setFillColor(textColor);
    auto bounds = text.getLocalBounds();
    text.setPosition({
        WIN_W - bounds.size.x - 12.f,
        (HEADER_H - bounds.size.y) / 2.f - 4.f
    });
    m_window.draw(text);
}

void GUIGame::drawBoard() {
    const float boardTop = HEADER_H;

    // Blue board background
    sf::RectangleShape bg({static_cast<float>(WIN_W), Board::ROWS * CELL_SIZE});
    bg.setPosition({0.f, boardTop});
    bg.setFillColor(sf::Color(30, 80, 200));
    m_window.draw(bg);

    // Hover column highlight
    if (!m_gameOver && m_hoverCol >= 0) {
        sf::RectangleShape col({CELL_SIZE, Board::ROWS * CELL_SIZE});
        col.setPosition({m_hoverCol * CELL_SIZE, boardTop});
        col.setFillColor(sf::Color(255, 255, 255, 25));
        m_window.draw(col);
    }

    // Discs / empty holes
    for (int r = 0; r < Board::ROWS; ++r) {
        for (int c = 0; c < Board::COLS; ++c) {
            sf::CircleShape disc(DISC_R);
            disc.setPosition({
                c * CELL_SIZE + (CELL_SIZE - DISC_R * 2.f) / 2.f,
                boardTop + r * CELL_SIZE + (CELL_SIZE - DISC_R * 2.f) / 2.f
            });
            disc.setFillColor(discColor(m_board.at(r, c)));
            m_window.draw(disc);
        }
    }
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

sf::Color GUIGame::discColor(Disc d) const {
    switch (d) {
        case Disc::Red:    return sf::Color(220, 50,  50);
        case Disc::Yellow: return sf::Color(240, 210, 30);
        default:           return sf::Color(12,  12,  50);   // dark empty hole
    }
}

int GUIGame::colFromX(float x) const {
    int col = static_cast<int>(x / CELL_SIZE);
    return (col >= 0 && col < Board::COLS) ? col : -1;
}

Player& GUIGame::currentPlayer() {
    return m_players[m_currentIdx];
}

void GUIGame::switchTurn() {
    m_currentIdx = 1 - m_currentIdx;
}
