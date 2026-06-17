#pragma once

#include "physics.h"

/// Represents the player's paddle control in the game.
class Paddle : public Rect {
public:
    /// Construct a paddle at the given position (top-left) and size (width, height).
    Paddle(float x, float y, float w, float h);

    /// Update paddle movement based on keyboard or mouse input.
    /// @param left True when left movement is active.
    /// @param right True when right movement is active.
    /// @param mouse_x Current mouse x position.
    /// @param mouse_active True when mouse input is active.
    void update(bool left, bool right, int mouse_x, bool mouse_active);

    /// Render the paddle using the provided renderer.
    void render(class Renderer* renderer);

    /// Return the paddle bounding rectangle for collision detection.
    Rect get_bounds() const;

    /// Set the horizontal movement speed of the paddle.
    void set_speed(float s) { speed = s; }

private:
    float speed;       ///< Paddle movement speed in pixels per second.
    int screen_width;  ///< Width of the active game window.
};
