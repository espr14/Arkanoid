#include "game.h"
#include "physics.h"
#include <sstream>
#include <random>

Game::Game(int width, int height)
    : renderer(width, height), paddle(350, 560, 100, 15),
      ball(400, 550, 5, 0, 50, width, height), brick_grid(30, 50, width, height),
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

// float in [min, max)
float random_float(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

void rotate(float& x, float& y, float angle) {
    float cos_a = cos(angle);
    float sin_a = sin(angle);
    float new_x = x * cos_a - y * sin_a;
    float new_y = x * sin_a + y * cos_a;
    x = new_x;
    y = new_y;
}

bool Game::update(float dt) {
    if (state == GameState::GAME_OVER_WIN || state == GameState::GAME_OVER_LOSS) {
        return false;
    }

    paddle.update(false, false, -1, false);
    ball.update(dt);

    Rect paddle_bounds = paddle.get_bounds();
    Circle ball_bounds = ball.get_bounds();

    if (ball.is_active() && Physics::circle_rect_collide(ball_bounds, paddle_bounds)) {
        float nx, ny;
        Physics::get_paddle_normal(ball_bounds, paddle_bounds, nx, ny);
        // make paddle a little random
        rotate(ball.vx, ball.vy, random_float(-1.f, 1.f));
        Physics::reflect_ball(ball.vx, ball.vy, nx, ny);

        if (ball.get_y() < paddle_bounds.y) {
            ball.set_y(paddle_bounds.y - ball_bounds.r);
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
    renderer.draw_text(ss.str(), 10, 10, Color(0xFFFFFF));

    ss.str("");
    ss << "Balls: " << balls_remaining;
    renderer.draw_text(ss.str(), 650, 10, Color(0xFFFFFF));

    switch(state) {
        case GameState::BALL_RELEASED:
            renderer.draw_text("Press SPACE to release ball", 200, 300, Color(0xFFFFFF));
            break;
        case GameState::GAME_OVER_WIN:
            renderer.draw_text("YOU WIN!", 300, 300, Color(0xFFFF00));
            break;
        case GameState::GAME_OVER_LOSS:
            renderer.draw_text("GAME OVER!", 300, 300, Color(0xFF0000));
            break;
        default: break;
    }

    renderer.present();
}

void Game::handle_input(bool left_key, bool right_key, bool space_key, int mouse_x, bool mouse_active) {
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
