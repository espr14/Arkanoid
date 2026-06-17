#pragma once

#include <cstdint>
#include "color.h"
#include "physics.h"

/// Represents a single brick in the Arkanoid grid.
class Brick : public Rect {
public:
    /// Construct a brick at the specified position and size.
    /// params x,y : The top-left position of the brick.
    /// @param w The width of the brick.
    /// @param h The height of the brick.
    /// @param points Score value awarded when this brick is destroyed.
    /// @param color The color used to render the brick.
    Brick(float x, float y, float w, float h, int points, const Color& color);

    /// Render the brick using the provided renderer.
    void render(class Renderer* renderer);

    /// Get the current bounding rectangle for collision detection.
    Rect get_bounds() const;

    /// Returns true when the brick is still active and visible.
    bool is_active() const { return active; }

    /// Mark the brick as destroyed.
    void destroy() { active = false; }

    /// Score value of the brick.
    int get_points() const { return points; }

    /// Render color for the brick.
    Color get_color() const { return color; }

private:
    int points;        ///< Points awarded when the brick is destroyed.
    Color color;       ///< Fill color used for rendering.
    bool active;       ///< Brick is active until destroyed.
};
