#include "game.h"
#include "physics.h"
#include <sstream>

Game::Game(int width, int height)
    : renderer(width, height), paddle(350, 560, 100, 15),
      ball(400, 550, 5), brick_grid(width, height),
      width(width), height(height), score(0), balls_remaining(3),
      state(GameState::BALL_RELEASED), running(true), space_pressed(false) {
}

Game::~Game() {
}

bool Game::init() {
    if (!renderer.init()) {
        return false;
    }

    paddle.set_speed(400.0f);
    ball.speed = 400.0f;
    brick_grid.init();

    ball.attach_to_paddle(paddle.get_bounds().x, paddle.get_bounds().w);

    return true;
}

bool Game::update(float dt) {
    if (state == GameState::GAME_OVER_WIN || state == GameState::GAME_OVER_LOSS) {
        return false;
    }

    paddle.update(false, false, -1, false);
    ball.update(dt, width, height);

    Rect paddle_bounds = paddle.get_bounds();
    Circle ball_bounds = ball.get_bounds();

    if (ball.is_active() && Physics::circle_rect_collide(ball_bounds, paddle_bounds)) {
        float nx, ny;
        Physics::get_paddle_normal(ball_bounds, paddle_bounds, nx, ny);
        Physics::reflect_ball(ball.vx, ball.vy, nx, ny);

        if (ball.y < paddle_bounds.y) {
            ball.y = paddle_bounds.y - ball.r;
        }
    }

    brick_grid.check_collisions(ball, score);

    if (ball.is_active() && ball.is_out_of_bounds()) {
        balls_remaining--;
        ball.reset();
        ball.attach_to_paddle(paddle_bounds.x, paddle_bounds.w);
        state = GameState::BALL_RELEASED;

        if (balls_remaining <= 0) {
            state = GameState::GAME_OVER_LOSS;
            return false;
        }
    }

    if (brick_grid.is_empty()) {
        state = GameState::GAME_OVER_WIN;
        return false;
    }

    update_ball_state();
    return true;
}

void Game::render() {
    renderer.clear();

    paddle.render(&renderer);
    ball.render(&renderer);
    brick_grid.render(&renderer);

    std::stringstream ss;
    ss << "Score: " << score;
    renderer.draw_text(ss.str(), 10, 10, 0xFFFFFF);

    ss.str("");
    ss << "Balls: " << balls_remaining;
    renderer.draw_text(ss.str(), 650, 10, 0xFFFFFF);

    if (state == GameState::BALL_RELEASED) {
        renderer.draw_text("Press SPACE to release ball", 200, 300, 0xFFFFFF);
    } else if (state == GameState::GAME_OVER_WIN) {
        renderer.draw_text("YOU WIN!", 300, 300, 0xFFFF00);
    } else if (state == GameState::GAME_OVER_LOSS) {
        renderer.draw_text("GAME OVER!", 300, 300, 0xFF0000);
    }

    renderer.present();
}

void Game::handle_input(bool left_key, bool right_key, bool space_key, int mouse_x, bool mouse_active) {
    Rect paddle_bounds = paddle.get_bounds();

    paddle.update(left_key, right_key, mouse_x, mouse_active);

    if (space_key && !space_pressed) {
        space_pressed = true;
        release_ball();
    }
    if (!space_key) {
        space_pressed = false;
    }
}

void Game::release_ball() {
    if (state == GameState::BALL_RELEASED) {
        Rect paddle_bounds = paddle.get_bounds();
        float center_x = paddle_bounds.x + paddle_bounds.w / 2;
        float release_vx = 200.0f;
        float release_vy = -300.0f;

        ball.release(release_vx, release_vy);
        state = GameState::PLAYING;
    }
}

void Game::update_ball_state() {
}

void Game::reset() {
    score = 0;
    balls_remaining = 3;
    state = GameState::BALL_RELEASED;
    brick_grid.init();
    ball.attach_to_paddle(paddle.get_bounds().x, paddle.get_bounds().w);
}

bool Game::should_close() const {
    return !running;
}
