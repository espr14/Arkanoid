#pragma once

#include "physics.h"

/// Represents the ball in the Arkanoid game.
class Ball {
public:
    /// Construct a ball at the given start position and radius.
    Ball(float x, float y, float r, int start_x, int start_y, int screen_width, int screen_height);

    /// Update the ball position and screen collision behavior.
    /// @param dt Delta time in seconds since the last frame.
    void update(float dt);

    /// Render the ball using the provided renderer.
    void render(class Renderer* renderer);

    /// Release the ball from the paddle with an initial velocity.
    /// @param vx Initial horizontal velocity.
    /// @param vy Initial vertical velocity.
    void release(float vx, float vy);

    /// Attach the ball to the paddle for launch.
    /// @param paddle_x Paddle horizontal position.
    /// @param paddle_w Paddle width.
    void attach_to_paddle(float paddle_x, float paddle_w);

    /// Returns the current collision bounds of the ball.
    Circle get_bounds() const;

    /// Current vertical position of the ball.
    float get_y() const { return y; }

    /// Ball radius used for collision and rendering.
    float get_radius() const { return r; }

    /// Set the ball's vertical position.
    void set_y(float new_y) { y = new_y; }

    /// Returns true if the ball is currently moving.
    bool is_active() const { return active; }

    /// Returns true when the ball has fallen below the bottom of the screen.
    bool is_out_of_bounds() const { return y > screen_height + 10; }

    /// Reset the ball back to an inactive state.
    void reset();

    float vx, vy;  ///< Current velocity components of the ball.
    float speed;   ///< Movement speed used during release and reflection.

private:
    float x, y, r;   ///< Ball position and radius.
    bool active;     ///< True when the ball is in motion.
    int screen_width, screen_height; ///< Dimensions of the game window for out-of-bounds checks.
    int start_x, start_y; ///< Initial position for resetting the ball.

};
