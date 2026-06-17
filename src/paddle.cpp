#include "paddle.h"
#include "renderer.h"

Paddle::Paddle(float x, float y, float w, float h)
    : x(x), y(y), w(w), h(h), speed(400.0f), screen_width(800) {}

void Paddle::update(bool left, bool right, int mouse_x, bool mouse_active) {
    float old_x = x;

    if (mouse_active && mouse_x >= 0) {
        x = mouse_x - w / 2;
    } else {
        if (left) x -= speed * (1.0f / 60.0f);
        if (right) x += speed * (1.0f / 60.0f);
    }

    if (x < 0) x = 0;
    if (x + w > screen_width) x = screen_width - w;
}

void Paddle::render(Renderer* renderer) {
    renderer->draw_rect(x, y, w, h, 0x00FF00);
}

Rect Paddle::get_bounds() const {
    return {x, y, w, h};
}
