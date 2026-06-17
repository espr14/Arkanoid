#pragma once

#include "renderer.h"
#include "paddle.h"
#include "ball.h"
#include "brick_grid.h"

enum class GameState {
    PLAYING,
    BALL_RELEASED,
    GAME_OVER_WIN,
    GAME_OVER_LOSS
};

class Game {
public:
    Game(int width, int height);
    ~Game();

    bool init();
    bool update(float dt);
    void render();
    void handle_input(bool left_key, bool right_key, bool space_key, int mouse_x, bool mouse_active);

    bool is_running() const { return running; }
    bool should_close() const { return !running; }

private:
    Renderer renderer;
    Paddle paddle;
    Ball ball;
    BrickGrid brick_grid;

    int width, height;
    int score;
    int balls_remaining;
    GameState state;
    bool running;
    bool space_pressed;

    void reset();
    void release_ball();
    void update_ball_state();
};
