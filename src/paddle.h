#pragma once

#include "physics.h"

class Paddle {
public:
    Paddle(float x, float y, float w, float h);

    void update(bool left, bool right, int mouse_x, bool mouse_active);
    void render(class Renderer* renderer);

    Rect get_bounds() const;
    void set_speed(float s) { speed = s; }

private:
    float x, y, w, h;
    float speed;
    int screen_width;
};
