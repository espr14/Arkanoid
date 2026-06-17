#include "ball.h"
#include "renderer.h"
#include "paddle.h"
#include <cmath>

Ball::Ball(float x, float y, float r)
    : x(x), y(y), r(r), vx(0), vy(0), speed(400.0f), active(false), screen_height(600) {}

void Ball::update(float dt, int screen_width, int screen_height) {
    this->screen_height = screen_height;

    if (!active) return;

    x += vx * dt;
    y += vy * dt;

    if (x - r < 0) {
        x = r;
        vx = -vx;
    }
    if (x + r > screen_width) {
        x = screen_width - r;
        vx = -vx;
    }
    if (y - r < 0) {
        y = r;
        vy = -vy;
    }
}

void Ball::render(Renderer* renderer) {
    renderer->draw_circle(x, y, r, 0xFF0000);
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
