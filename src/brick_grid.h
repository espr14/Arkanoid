#pragma once

#include <vector>
#include "brick.h"
#include "ball.h"

class BrickGrid {
public:
    BrickGrid(int x, int y, int screen_width, int screen_height);

    void init();
    void render(class Renderer* renderer);
    void check_collisions(Ball& ball, int& score);

    int get_brick_count() const;
    bool is_empty() const;

private:
    std::vector<Brick> bricks;
    int count = 0; //< Count of active bricks in the grid.
    int x, y; //< Top-left position of the grid.
    int screen_width, screen_height;
    int grid_rows, grid_cols;

    void create_bricks();
};
