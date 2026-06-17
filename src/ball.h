#pragma once

#include "physics.h"

class Ball {
public:
    Ball(float x, float y, float r);

    void update(float dt, int screen_width, int screen_height);
    void render(class Renderer* renderer);
    void release(float vx, float vy);
    void attach_to_paddle(float paddle_x, float paddle_w);

    Circle get_bounds() const;
    float get_y() const { return y; }
    float get_radius() const { return r; }
    void set_y(float new_y) { y = new_y; }
    bool is_active() const { return active; }
    bool is_out_of_bounds() const { return y > screen_height + 10; }
    void reset();

    float vx, vy;
    float speed;

private:
    float x, y, r;
    bool active;
    int screen_height;
};
