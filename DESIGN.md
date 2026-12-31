# Breakout – Data-Oriented Design

## 1. Game Entities and Amounts

| Entity | Amount | Changes during gameplay |
|---|---|---|
| Ball | Exactly 1 | Position and velocity change every frame |
| Paddle | Exactly 1 | Horizontal position changes every frame |
| Bricks | 60 initially (6 rows x 10 columns) | Active bricks decrease from 60 to 0 |
| Score | Exactly 1 integer | Increases when a brick is destroyed |
| Highscores | 0 or more | New scores are added after game over |

The ball and paddle always exist during gameplay.
The number of active bricks decreases as the player destroys them.
The highscore collection can grow whenever a new game score is saved.

## 2. Data Description

### Ball

The Ball struct contains:
- Position (x, y)
- Velocity (x, y)
- Radius

The ball is accessed every frame for movement, collision detection
and rendering.

### Paddle

The Paddle struct contains:
- Rectangle position (x, y)
- Width
- Height

The paddle is accessed every frame for mouse input, collision
detection and rendering.

### Bricks

Each Brick contains:
- Rectangle position (x, y)
- Width and height
- Active state
- Point value

There are initially 60 bricks arranged in 6 rows and 10 columns.

Bricks are stored in a contiguous std::vector<Brick>.
The vector contains between 0 and 60 bricks during normal gameplay.
Destroyed bricks remain in the vector but their active state becomes false.

The collision and rendering systems process bricks in loops.
This means brick data is accessed in sequential bursts rather than
accessing random individual bricks.

### Score

The score is stored as one integer.

It increases when a brick is destroyed.
It is accessed when a brick collision happens and when the score
is displayed on screen.

### Highscores

Highscores are stored in std::vector<int>.

The collection can contain zero or more scores.
Scores are loaded from highscore.txt at startup.

When the player loses, the current score is added, all scores are
sorted in descending order and saved to the file.

Only the five highest scores are displayed.

## 3. Data Access Patterns

| System | Data fields needed | Frequency | Access pattern |
|---|---|---|---|
| Input | Game state, mouse position | Every frame | Single paddle update |
| Ball movement | Ball position, velocity | Every frame | Single entity |
| Paddle movement | Paddle rectangle | Every frame | Single entity |
| Collision detection | Ball position and radius, paddle rectangle, brick rectangles and active flags | Every frame | Ball checks paddle and loops over bricks |
| Brick destruction | Brick active state, brick points, score | On collision | One brick at a time |
| Rendering | Ball, paddle, active brick rectangles, score, level and highscores | Every frame | Sequential loops over bricks and scores |
| Highscore loading | Score values | At startup | Sequential file reading |
| Highscore saving | All scores and current score | At game over | Sequential write after sorting |

## 4. Constant and Variable Data

- Ball count: always 1.
- Paddle count: always 1.
- Initial brick count: exactly 60.
- Active brick count: between 0 and 60.
- Highscore count: variable and can grow over time.
- Score: one integer that changes during gameplay.

The brick collection uses std::vector because the number of
active bricks changes during the game.

## 5. Data-Oriented Design Decisions

- Related data is grouped in simple structs.
- Bricks are stored in a contiguous std::vector<Brick>.
- Bricks are processed sequentially in loops.
- Systems operate directly on the data they need.
- The collision system only needs ball, paddle and brick collision data.
- The rendering system reads the data needed to draw the game.
- Highscores are processed in batches when loading and saving.
- There is no separate update function for every individual brick.

The goal is to organize data according to how frequently it is
accessed and how systems process it, rather than organizing the
game around individual objects.
