#include "brick_grid.h"
#include "renderer.h"
#include "physics.h"
#include <cstdlib>
#include <ctime>

BrickGrid::BrickGrid(int screen_width, int screen_height)
    : screen_width(screen_width), screen_height(screen_height), grid_rows(4), grid_cols(10) {
    srand(time(nullptr));
}

void BrickGrid::init() {
    create_bricks();
}

void BrickGrid::create_bricks() {
    bricks.clear();

    float brick_width = 70.0f;
    float brick_height = 15.0f;
    float start_x = 10.0f;
    float start_y = 30.0f;
    float padding = 5.0f;

    uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00};
    int points[] = {100, 100, 50, 50};

    for (int row = 0; row < grid_rows; row++) {
        for (int col = 0; col < grid_cols; col++) {
            float x = start_x + col * (brick_width + padding);
            float y = start_y + row * (brick_height + padding);

            int color_idx = rand() % 4;
            uint32_t color = colors[color_idx];
            int point_value = points[color_idx];

            bricks.emplace_back(x, y, brick_width, brick_height, point_value, color);
        }
    }
}

void BrickGrid::render(Renderer* renderer) {
    for (auto& brick : bricks) {
        brick.render(renderer);
    }
}

void BrickGrid::check_collisions(Ball& ball, int& score) {
    if (!ball.is_active()) return;

    Circle ball_bounds = ball.get_bounds();
    bool hit = false;

    for (auto& brick : bricks) {
        if (!brick.is_active()) continue;

        Rect brick_bounds = brick.get_bounds();
        if (Physics::circle_rect_collide(ball_bounds, brick_bounds)) {
            float nx, ny;
            Physics::get_paddle_normal(ball_bounds, brick_bounds, nx, ny);
            Physics::reflect_ball(ball.vx, ball.vy, nx, ny);
            brick.destroy();
            score += brick.get_points();
            hit = true;
            break;
        }
    }
}

int BrickGrid::get_brick_count() const {
    int count = 0;
    for (const auto& brick : bricks) {
        if (brick.is_active()) count++;
    }
    return count;
}

bool BrickGrid::is_empty() const {
    return get_brick_count() == 0;
}
