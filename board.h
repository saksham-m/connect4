#pragma once

#include <array>
#include "disc.h"

class Board {
public:
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;
    static constexpr int WIN_LENGTH = 4;

    Board();

    // Returns true if disc was placed, false if column is full
    bool dropDisc(int col, Disc disc);

    bool checkWin(Disc disc) const;
    bool isFull() const;

    Disc at(int row, int col) const;

    void display() const;
    void reset();

private:
    std::array<std::array<Disc, COLS>, ROWS> m_grid;

    // Returns the row where a disc would land in col, or -1 if full
    int nextRow(int col) const;

    // Count consecutive discs from (row, col) in direction (dr, dc)
    int countInDirection(int row, int col, int dr, int dc, Disc disc) const;

    bool inBounds(int row, int col) const;
};
