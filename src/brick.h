#pragma once

#include <cstdint>
#include "physics.h"

class Brick {
public:
    Brick(float x, float y, float w, float h, int points, uint32_t color);

    void render(class Renderer* renderer);
    Rect get_bounds() const;

    bool is_active() const { return active; }
    void destroy() { active = false; }
    int get_points() const { return points; }
    uint32_t get_color() const { return color; }

private:
    float x, y, w, h;
    int points;
    uint32_t color;
    bool active;
};
