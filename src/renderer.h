#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "color.h"

/// Wrapper around SDL rendering and text drawing functionality.
class Renderer {
public:
    /// Construct the renderer for the given screen size.
    Renderer(int width, int height);
    ~Renderer();

    /// Initialize SDL, window, renderer, and font resources.
    bool init();

    /// Clear the current frame buffer.
    void clear();

    /// Present the rendered frame to the display.
    void present();

    /// Release SDL resources and shut down subsystems.
    void shutdown();

    /// Draw a filled rectangle with the given color.
    void draw_rect(float x, float y, float w, float h, const Color& color);

    /// Draw a filled circle with the given color.
    void draw_circle(float x, float y, float radius, const Color& color);

    /// Draw text at the specified screen position.
    void draw_text(const std::string& text, float x, float y, const Color& color);

    int get_width() const { return width; }
    int get_height() const { return height; }
    SDL_Renderer* get_renderer() { return renderer; }

private:
    int width, height;        ///< Screen dimensions for rendering.
    SDL_Window* window;       ///< SDL window handle.
    SDL_Renderer* renderer;   ///< SDL renderer handle.
    TTF_Font* font;           ///< Font used for text rendering.
};
