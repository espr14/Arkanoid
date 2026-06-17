#include "paddle.h"
#include "renderer.h"

Paddle::Paddle(float x, float y, float w, float h)
    : speed(400.0f), screen_width(800) {
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
}

void Paddle::update(bool left, bool right, int mouse_x, bool mouse_active) {
    if (mouse_active && mouse_x >= 0) {
        this->x = mouse_x - this->w / 2;
    } else {
        if (left) this->x -= speed * (1.0f / 60.0f);
        if (right) this->x += speed * (1.0f / 60.0f);
    }

    if (this->x < 0) this->x = 0;
    if (this->x + this->w > screen_width) this->x = screen_width - this->w;
}

void Paddle::render(Renderer* renderer) {
    renderer->draw_rect(x, y, w, h, Color(0x00FF00));
}

Rect Paddle::get_bounds() const {
    return {x, y, w, h};
}
