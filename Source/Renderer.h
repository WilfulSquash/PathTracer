#pragma once

#include <SDL3/SDL.h>

class Renderer
{
public:
    Renderer() = default;
    ~Renderer();

    bool Initialize(const char* title, int width, int height);
    void Present(SDL_Texture* texture);

    SDL_Renderer* GetRenderer() const { return m_renderer; }

private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
};