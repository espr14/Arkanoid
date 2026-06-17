#include "physics.h"
#include <cmath>

float sq(float x) {
    return x * x;
}  

bool Physics::rect_collide(const Rect& a, const Rect& b) {
    return !(a.x + a.w < b.x || b.x + b.w < a.x ||
             a.y + a.h < b.y || b.y + b.h < a.y);
}

bool Physics::circle_rect_collide(const Circle& c, const Rect& r) {
    float closest_x = c.x;
    float closest_y = c.y;

    if (c.x < r.x) closest_x = r.x;
    else if (c.x > r.x + r.w) closest_x = r.x + r.w;

    if (c.y < r.y) closest_y = r.y;
    else if (c.y > r.y + r.h) closest_y = r.y + r.h;

    float dx = c.x - closest_x;
    float dy = c.y - closest_y;
    return (sq(dx) + sq(dy)) < sq(c.r);
}

bool Physics::point_in_rect(float x, float y, const Rect& r) {
    return x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h;
}

void Physics::reflect_ball(float& vx, float& vy, float nx, float ny) {
    float dot = vx * nx + vy * ny;
    vx -= 2 * dot * nx;
    vy -= 2 * dot * ny;
}

void Physics::get_paddle_normal(const Circle& ball, const Rect& paddle, float& nx, float& ny) {
    float closest_x = ball.x;
    if (ball.x < paddle.x) closest_x = paddle.x;
    else if (ball.x > paddle.x + paddle.w) closest_x = paddle.x + paddle.w;

    float closest_y = ball.y;
    if (ball.y < paddle.y) closest_y = paddle.y;
    else if (ball.y > paddle.y + paddle.h) closest_y = paddle.y + paddle.h;

    float dx = ball.x - closest_x;
    float dy = ball.y - closest_y;
    float len = sqrt(sq(dx) + sq(dy));

    if (len > 0) {
        nx = dx / len;
        ny = dy / len;
    } else {
        nx = 0;
        ny = -1;
    }
}
