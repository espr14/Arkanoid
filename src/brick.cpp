#include "brick.h"
#include "renderer.h"

Brick::Brick(float x, float y, float w, float h, int points, const Color& color)
    : points(points), color(color), active(true) {
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
}

void Brick::render(Renderer* renderer) {
    if (active) {
        renderer->draw_rect(x, y, w, h, color);
    }
}

Rect Brick::get_bounds() const {
    return {x, y, w, h};
}
