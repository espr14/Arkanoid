#include "brick.h"
#include "renderer.h"

Brick::Brick(float x, float y, float w, float h, int points, uint32_t color)
    : x(x), y(y), w(w), h(h), points(points), color(color), active(true) {}

void Brick::render(Renderer* renderer) {
    if (active) {
        renderer->draw_rect(x, y, w, h, color);
    }
}

Rect Brick::get_bounds() const {
    return {x, y, w, h};
}
