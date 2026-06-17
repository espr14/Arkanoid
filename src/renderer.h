#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

class Renderer {
public:
    Renderer(int width, int height);
    ~Renderer();

    bool init();
    void clear();
    void present();
    void shutdown();

    void draw_rect(float x, float y, float w, float h, uint32_t color);
    void draw_circle(float x, float y, float radius, uint32_t color);
    void draw_text(const std::string& text, float x, float y, uint32_t color);

    int get_width() const { return width; }
    int get_height() const { return height; }
    SDL_Renderer* get_renderer() { return renderer; }

private:
    int width, height;
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
};
