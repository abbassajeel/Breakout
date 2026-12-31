#include "raylib.h"
#include <vector>
#include <fstream>
#include <algorithm>
#include <cmath>

constexpr int W = 1000;
constexpr int H = 700;
constexpr int ROWS = 6;
constexpr int COLS = 10;

struct Ball {
    Vector2 pos;
    Vector2 velocity;
    float radius = 9;
};

struct Paddle {
    Rectangle rect;
};

struct Brick {
    Rectangle rect;
    bool active = true;
    int points = 10;
};

enum class State { START, PLAYING, WIN, LOSE };

Ball ball;
Paddle paddle;
std::vector<Brick> bricks;
std::vector<int> highscores;

State state = State::START;

int score = 0;
int level = 1;
float speed = 360;

void LoadScores() {
    highscores.clear();
    std::ifstream file("highscore.txt");
    int value;

    while (file >> value)
        if (value >= 0) highscores.push_back(value);

    std::sort(highscores.rbegin(), highscores.rend());
}

void SaveScore() {
    highscores.push_back(score);
    std::sort(highscores.rbegin(), highscores.rend());

    std::ofstream file("highscore.txt");
    for (int value : highscores)
        file << value << '\n';
}

void ResetBall() {
    paddle.rect = {435, 640, 130, 18};
    ball.pos = {500, 620};
    ball.velocity = {0, 0};
}

void CreateBricks() {
    bricks.clear();

    float bw = 82;
    float bh = 22;
    float gap = 7;

    float startX = (W - (COLS * bw + (COLS - 1) * gap)) / 2;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            Brick b;
            b.rect = {
                startX + col * (bw + gap),
                110.0f + row * (bh + gap),
                bw, bh
            };
            b.points = (ROWS - row) * 10;
            bricks.push_back(b);
        }
    }
}

void StartGame() {
    ball.velocity = {speed * 0.45f, -speed * 0.89f};
    state = State::PLAYING;
}

void UpdatePaddle() {
    paddle.rect.x = GetMouseX() - paddle.rect.width / 2;

    paddle.rect.x = std::clamp(
        paddle.rect.x,
        0.0f,
        W - paddle.rect.width
    );
}

void UpdateBall(float dt) {
    ball.pos.x += ball.velocity.x * dt;
    ball.pos.y += ball.velocity.y * dt;

    if (ball.pos.x - ball.radius <= 0 ||
        ball.pos.x + ball.radius >= W)
        ball.velocity.x *= -1;

    if (ball.pos.y - ball.radius <= 0)
        ball.velocity.y = fabs(ball.velocity.y);

    if (ball.velocity.y > 0 &&
        CheckCollisionCircleRec(ball.pos, ball.radius, paddle.rect)) {

        float center = paddle.rect.x + paddle.rect.width / 2;
        float hit = (ball.pos.x - center) / (paddle.rect.width / 2);
        hit = std::clamp(hit, -1.0f, 1.0f);

        ball.velocity.x = hit * speed * 0.85f;

        float vertical = sqrtf(
            speed * speed - ball.velocity.x * ball.velocity.x
        );

        ball.velocity.y = -vertical;
        ball.pos.y = paddle.rect.y - ball.radius;
    }

    for (Brick& b : bricks) {
        if (!b.active) continue;

        if (CheckCollisionCircleRec(ball.pos, ball.radius, b.rect)) {
            b.active = false;
            score += b.points;
            ball.velocity.y *= -1;
            break;
        }
    }

    if (ball.pos.y - ball.radius > H) {
        SaveScore();
        state = State::LOSE;
    }

    bool any = false;

    for (const Brick& b : bricks)
        if (b.active) {
            any = true;
            break;
        }

    if (!any) state = State::WIN;
}

void DrawGame() {
    ClearBackground(Color{15, 20, 40, 255});

    DrawText(TextFormat("SCORE: %d", score), 30, 25, 25, WHITE);
    DrawText(TextFormat("LEVEL: %d", level), 440, 25, 25, YELLOW);

    DrawText("TOP 5", 800, 18, 20, GOLD);

    for (int i = 0; i < 5; i++) {
        int value = i < (int)highscores.size() ? highscores[i] : 0;

        DrawText(
            TextFormat("%d. %d", i + 1, value),
            800, 42 + i * 22, 17, WHITE
        );
    }

    Color colors[] = {RED, ORANGE, GOLD, GREEN, SKYBLUE, PURPLE};

    for (int i = 0; i < (int)bricks.size(); i++) {
        if (!bricks[i].active) continue;

        DrawRectangleRec(bricks[i].rect, colors[i / COLS]);
        DrawRectangleLinesEx(bricks[i].rect, 1, WHITE);
    }

    DrawRectangleRec(paddle.rect, BLUE);
    DrawCircleV(ball.pos, ball.radius, YELLOW);

    DrawFPS(20, H - 30);

    if (state == State::START) {
        DrawRectangle(0, 290, W, 110, Fade(BLACK, 0.75f));
        DrawText("PRESS SPACE TO START", 270, 325, 32, WHITE);
    }

    if (state == State::WIN) {
        DrawRectangle(0, 290, W, 110, Fade(BLACK, 0.75f));
        DrawText("YOU WIN!", 390, 310, 40, GREEN);
        DrawText("PRESS SPACE FOR NEXT LEVEL", 250, 355, 25, WHITE);
    }

    if (state == State::LOSE) {
        DrawRectangle(0, 290, W, 110, Fade(BLACK, 0.75f));
        DrawText("GAME OVER", 365, 310, 40, RED);
        DrawText("PRESS SPACE TO RESTART", 270, 355, 25, WHITE);
    }
}

int main() {
    InitWindow(W, H, "Breakout Game");
    SetTargetFPS(60);

    LoadScores();
    CreateBricks();
    ResetBall();

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        UpdatePaddle();

        if (state == State::START) {
            ball.pos.x = paddle.rect.x + paddle.rect.width / 2;

            if (IsKeyPressed(KEY_SPACE))
                StartGame();
        }
        else if (state == State::PLAYING) {
            UpdateBall(dt);
        }
        else if (state == State::WIN && IsKeyPressed(KEY_SPACE)) {
            level++;
            speed *= 1.20f;
            CreateBricks();
            ResetBall();
            state = State::START;
        }
        else if (state == State::LOSE && IsKeyPressed(KEY_SPACE)) {
            score = 0;
            level = 1;
            speed = 360;
            CreateBricks();
            ResetBall();
            LoadScores();
            state = State::START;
        }

        BeginDrawing();
        DrawGame();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
