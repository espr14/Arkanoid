#include "ball.h"
#include "renderer.h"
#include "paddle.h"
#include <cmath>

Ball::Ball(float x, float y, float r, int start_x, int start_y, int screen_width, int screen_height)
    : vx(0), vy(0), speed(400.0f), x(x), y(y), r(r), active(false), screen_width(screen_width), screen_height(screen_height), start_x(start_x), start_y(start_y) {}

void Ball::update(float dt) {
    if (!active) return;

    x += vx * dt;
    y += vy * dt;

    if (x - r < start_x) {
        x = start_x + r;
        vx = -vx;
    }
    if (x + r > screen_width) {
        x = screen_width - r;
        vx = -vx;
    }
    if (y - r < start_y) {
        y = start_y + r;
        vy = -vy;
    }
}

void Ball::render(Renderer* renderer) {
    renderer->draw_circle(x, y, r, Color(0xFF0000));
}

void Ball::release(float vx_in, float vy_in) {
    active = true;
    float len = sqrt(vx_in * vx_in + vy_in * vy_in);
    if (len > 0) {
        vx = (vx_in / len) * speed;
        vy = (vy_in / len) * speed;
    } else {
        vy = -speed;
        vx = 0;
    }
}

void Ball::attach_to_paddle(float paddle_x, float paddle_w) {
    active = false;
    x = paddle_x + paddle_w / 2;
    y = 550;
    vx = 0;
    vy = 0;
}

Circle Ball::get_bounds() const {
    return {x, y, r};
}

void Ball::reset() {
    vx = 0;
    vy = 0;
    active = false;
}
