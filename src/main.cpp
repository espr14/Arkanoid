#include "game.h"
#include <SDL2/SDL.h>
#include <iostream>


int main(int /*argc*/, char* /*argv*/[]) {
    Game game(800, 600);

    if (!game.init()) {
        std::cerr << "Failed to initialize game" << std::endl;
        return 1;
    }

    bool running = true;
    bool left_pressed = false;
    bool right_pressed = false;
    bool space_pressed = false;

    SDL_Event event;
    uint32_t last_time = SDL_GetTicks();

    while (running) {
        uint32_t current_time = SDL_GetTicks();
        float dt = (current_time - last_time) / 1000.0f;
        if (dt > 0.016f) dt = 0.016f;
        last_time = current_time;

        int mouse_x = -1;
        bool mouse_active = false;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_KEYDOWN:
                    if (event.key.keysym.sym == SDLK_LEFT) left_pressed = true;
                    if (event.key.keysym.sym == SDLK_RIGHT) right_pressed = true;
                    if (event.key.keysym.sym == SDLK_SPACE) space_pressed = true;
                    if (event.key.keysym.sym == SDLK_ESCAPE) running = false;
                    break;

                case SDL_KEYUP:
                    if (event.key.keysym.sym == SDLK_LEFT) left_pressed = false;
                    if (event.key.keysym.sym == SDLK_RIGHT) right_pressed = false;
                    if (event.key.keysym.sym == SDLK_SPACE) space_pressed = false;
                    break;

                case SDL_MOUSEMOTION:
                    mouse_x = event.motion.x;
                    mouse_active = true;
                    break;

                case SDL_WINDOWEVENT:
                    if (event.window.event == SDL_WINDOWEVENT_LEAVE) {
                        mouse_active = false;
                    }
                    break;
            }
        }

        game.handle_input(left_pressed, right_pressed, space_pressed, mouse_x, mouse_active);

        if (!game.update(dt)) {
            break;
        }

        game.render();
    }

    return 0;
}
