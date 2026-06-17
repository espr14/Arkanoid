#include "brick_grid.h"
#include "renderer.h"
#include "physics.h"
#include <cstdlib>
#include <ctime>

const std::vector<Color> colors{Color(0xFF0000), Color(0x00FF00), Color(0x0000FF), Color(0xFFFF00)};
const std::vector<int> points{100, 150, 50, 10};
const float brick_width = 70.0f;
const float brick_height = 15.0f;
const float padding = 5.0f;


BrickGrid::BrickGrid(int x, int y, int screen_width, int screen_height)
    : x(x), y(y), screen_width(screen_width), screen_height(screen_height), grid_rows(4), grid_cols(10) {
    srand(time(nullptr));
}

void BrickGrid::init() {
    create_bricks();
}

void BrickGrid::create_bricks() {
    bricks.clear();

    for (int row = 0; row < grid_rows; row++) {
        for (int col = 0; col < grid_cols; col++) {
            float x = this->x + col * (brick_width + padding);
            float y = this->y + row * (brick_height + padding);

            int color_idx = rand() % colors.size();
            int points_idx = rand() % points.size();

            bricks.emplace_back(x, y, brick_width, brick_height, points[points_idx], colors[color_idx]);
            count++;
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

    for (auto& brick : bricks) {
        if (!brick.is_active()) continue;

        Rect brick_bounds = brick.get_bounds();
        if (!Physics::circle_rect_collide(ball_bounds, brick_bounds)) continue;

        float nx, ny;
        Physics::get_paddle_normal(ball_bounds, brick_bounds, nx, ny);
        Physics::reflect_ball(ball.vx, ball.vy, nx, ny);
        brick.destroy();
        count--;
        score += brick.get_points();
        break;
    }
}

bool BrickGrid::is_empty() const {
    return count == 0;
}
