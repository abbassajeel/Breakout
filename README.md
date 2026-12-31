cat > README.md <<'EOF'
# Breakout Game

A classic Breakout game developed in C++ using Raylib.

## Features

- 6 rows and 10 columns of bricks (60 bricks).
- Mouse-controlled paddle.
- Automatically moving ball.
- Ball collision with walls and paddle.
- Bricks are destroyed when hit by the ball.
- Score increases when bricks are destroyed.
- Start screen with Spacebar input.
- Win screen and next-level progression.
- Ball speed increases by 20% after clearing a level.
- Game over and restart screen.
- Top 5 highscores displayed.
- All scores saved in highscore.txt.
- Data-oriented design using C++ structs and vectors.

## Controls

| Key / Input | Action |
|---|---|
| Mouse | Move paddle |
| Space | Start game |
| Space | Continue after winning |
| Space | Restart after losing |
| ESC | Exit game |

## Requirements

- C++17 compiler
- CMake
- Raylib 6.x
- Linux desktop with X11 support

## Build Instructions

Create a build directory:

    cmake -S . -B build

Compile:

    cmake --build build

Run:

    ./bin/Breakout

## Highscores

The game stores all player scores in highscore.txt.

Scores are saved in descending order. Only the top five are displayed.

## Data-Oriented Design

See DESIGN.md for the explanation of entities, data access patterns and system organization.

## Author

Student C++ Assignment
EOF