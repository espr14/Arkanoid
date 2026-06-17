#pragma once

class Rect {
public:
    float x, y, w, h;
};

struct Circle {
    float x, y, r;
};

class Physics {
public:
    static bool rect_collide(const Rect& a, const Rect& b);
    static bool circle_rect_collide(const Circle& c, const Rect& r);
    static bool point_in_rect(float x, float y, const Rect& r);

    static void reflect_ball(float& vx, float& vy, float nx, float ny);
    static void get_paddle_normal(const Circle& ball, const Rect& paddle, float& nx, float& ny);
};
