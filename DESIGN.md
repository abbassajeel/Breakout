# Breakout – Data-Oriented Design

## 1. Game Entities

| Entity | Amount | Changes during gameplay |
|---|---|---|
| Ball | 1 | Position and velocity change |
| Paddle | 1 | Horizontal position changes |
| Bricks | 60 initially | Active bricks decrease when destroyed |
| Highscores | All recorded scores | New scores are added after game over |

## 2. Data Description

### Ball

The ball contains:
- Position (x, y)
- Velocity (x, y)
- Radius

The ball is accessed every frame for movement, collision detection and rendering.

### Paddle

The paddle contains:
- Rectangle position (x, y)
- Width
- Height

The paddle is accessed every frame for mouse input, collision detection and rendering.

### Bricks

Each brick contains:
- Rectangle position
- Width and height
- Active state
- Point value

There are initially 60 bricks arranged in 6 rows and 10 columns.

Bricks are stored in a contiguous std::vector<Brick>.

They are processed in loops for collision detection and rendering. Their active state changes when destroyed.

### Score

The score is an integer that increases when a brick is destroyed.

It is accessed when a brick is destroyed and when the current score is displayed.

### Highscores

All scores are stored in a std::vector<int>.

Scores are loaded from highscore.txt at startup.

New scores are added after the player loses the ball. Scores are sorted in descending order and saved to the file.

Only the top five scores are displayed on screen.

## 3. Systems and Data Access

| System | Data accessed | Frequency |
|---|---|---|
| Input | Paddle, game state | Every frame |
| Ball movement | Ball | Every frame |
| Paddle movement | Paddle | Every frame |
| Collision detection | Ball, paddle, bricks | Every frame |
| Brick destruction | Bricks, score | On collision |
| Rendering | Ball, paddle, bricks, score | Every frame |
| Highscore loading | Highscores | At startup |
| Highscore saving | Highscores, score | At game over |

## 4. Data-Oriented Design Decisions

- Related data is grouped using structs.
- Bricks are stored in a contiguous std::vector.
- Bricks are processed using loops.
- Game systems are separated from data structures.
- Data is accessed according to the needs of each system.
- We avoid unnecessary object-oriented structures and per-entity update functions.

The goal is to organize data based on how it is accessed and processed by the game systems.
