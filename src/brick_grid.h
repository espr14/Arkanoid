#pragma once

#include <vector>
#include "brick.h"
#include "ball.h"

class BrickGrid {
public:
    BrickGrid(int screen_width, int screen_height);

    void init();
    void render(class Renderer* renderer);
    void check_collisions(Ball& ball, int& score);

    int get_brick_count() const;
    bool is_empty() const;

private:
    std::vector<Brick> bricks;
    int screen_width, screen_height;
    int grid_rows, grid_cols;

    void create_bricks();
};
