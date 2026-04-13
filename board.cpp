#include "board.h"

#include <iostream>

Board::Board() {
    reset();
}

void Board::reset() {
    for (auto& row : m_grid)
        row.fill(Disc::Empty);
}

bool Board::dropDisc(int col, Disc disc) {
    int row = nextRow(col);
    if (row == -1) return false;
    m_grid[row][col] = disc;
    return true;
}

bool Board::checkWin(Disc disc) const {
    // Check all directions: horizontal, vertical, two diagonals
    static constexpr int dirs[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (m_grid[r][c] != disc) continue;
            for (auto& d : dirs) {
                // Count in positive direction + negative direction - 1 (for the origin cell)
                int count = countInDirection(r, c, d[0], d[1], disc)
                          + countInDirection(r, c, -d[0], -d[1], disc)
                          - 1;
                if (count >= WIN_LENGTH) return true;
            }
        }
    }
    return false;
}

bool Board::isFull() const {
    for (int c = 0; c < COLS; ++c)
        if (nextRow(c) != -1) return false;
    return true;
}

void Board::display() const {
    std::cout << "\n";
    for (int r = 0; r < ROWS; ++r) {
        std::cout << "| ";
        for (int c = 0; c < COLS; ++c) {
            char ch;
            switch (m_grid[r][c]) {
                case Disc::Red:    ch = 'R'; break;
                case Disc::Yellow: ch = 'Y'; break;
                default:           ch = '.'; break;
            }
            std::cout << ch << ' ';
        }
        std::cout << "|\n";
    }
    std::cout << "+";
    for (int c = 0; c < COLS; ++c) std::cout << "--";
    std::cout << "-+\n";
    std::cout << "  ";
    for (int c = 0; c < COLS; ++c) std::cout << (c + 1) << " ";
    std::cout << "\n\n";
}

Disc Board::at(int row, int col) const {
    return m_grid[row][col];
}

int Board::nextRow(int col) const {
    for (int r = ROWS - 1; r >= 0; --r)
        if (m_grid[r][col] == Disc::Empty) return r;
    return -1;
}

int Board::countInDirection(int row, int col, int dr, int dc, Disc disc) const {
    int count = 0;
    int r = row, c = col;
    while (inBounds(r, c) && m_grid[r][c] == disc) {
        ++count;
        r += dr;
        c += dc;
    }
    return count;
}

bool Board::inBounds(int row, int col) const {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}
