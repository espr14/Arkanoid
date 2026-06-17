#pragma once

#include "renderer.h"
#include "paddle.h"
#include "ball.h"
#include "brick_grid.h"

/// Possible game states for Arkanoid.
enum class GameState {
    PLAYING,
    BALL_RELEASED,
    GAME_OVER_WIN,
    GAME_OVER_LOSS
};

/// Main game controller that manages state, input, updates, and rendering.
class Game {
public:
    /// Construct the game with the given screen dimensions.
    Game(int width, int height);
    ~Game();

    /// Initialize SDL, renderer, and game objects.
    bool init();

    /// Update game logic by delta time.
    /// @param dt Time elapsed since last frame.
    bool update(float dt);

    /// Render the current game state.
    void render();

    /// Handle player input from keyboard and mouse.
    void handle_input(bool left_key, bool right_key, bool space_key, int mouse_x, bool mouse_active);

    /// Returns true while the game loop should continue.
    bool is_running() const { return running; }

    /// Returns true when the game should close.
    bool should_close() const { return !running; }

private:
    Renderer renderer;   ///< SDL renderer wrapper.
    Paddle paddle;       ///< Player paddle.
    Ball ball;           ///< Ball controlled by the physics engine.
    BrickGrid brick_grid;///< Grid of bricks to destroy.

    int width, height;   ///< Screen dimensions.
    int score;           ///< Current player score.
    int balls_remaining; ///< Number of balls left.
    GameState state;     ///< Current game state.
    bool running;        ///< True while the game loop is active.
    bool space_pressed;  ///< Debounce state for spacebar input.

    void reset();             ///< Reset the game to its starting state.
    void release_ball();      ///< Launch the ball from the paddle.
    void update_ball_state(); ///< Update any ball-specific game state.
};
