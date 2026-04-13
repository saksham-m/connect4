# Connect 4

A terminal and GUI implementation of Connect 4 in C++17, with an SFML 3 graphical frontend.

## Features

- Two-player local gameplay
- GUI built with SFML 3 — hover preview, column highlight, win/draw detection
- Console fallback with no dependencies

## Requirements

- C++17 compiler
- [SFML 3](https://www.sfml-dev.org/) (GUI only)

```bash
# macOS
brew install sfml
```

## Build

```bash
# Console version
make

# GUI version
make gui
```

## Run

```bash
# Console
./connect4

# GUI
./connect4_gui
```

## How to Play

Both versions prompt for two player names at startup. Player 1 is **Red (R)**, Player 2 is **Yellow (Y)**.

**GUI controls:**
- Move mouse over a column to preview where your disc will land
- Left-click to drop
- Press **R** after the game ends to play again

**Console controls:**
- Enter a column number (1–7) when prompted

## Project Structure

```
├── disc.h          # Disc enum (Empty, Red, Yellow)
├── player.h/cpp    # Player — name + disc color
├── board.h/cpp     # Board — 6×7 grid, drop, win/draw detection
├── game.h/cpp      # Game — console turn loop and input
├── gui_game.h/cpp  # GUIGame — SFML window, rendering, mouse input
├── main.cpp        # Console entry point
├── gui_main.cpp    # GUI entry point
└── Makefile
```
