#include "Renderer.h"

Renderer::~Renderer()
{
    if (m_renderer)
        SDL_DestroyRenderer(m_renderer);

    if (m_window)
        SDL_DestroyWindow(m_window);

    SDL_Quit();
}

bool Renderer::Initialize(const char* title, int width, int height)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;

    return SDL_CreateWindowAndRenderer(
        title,
        width,
        height,
        0,
        &m_window,
        &m_renderer
    );
}

void Renderer::Present(SDL_Texture* texture)
{
    SDL_RenderTexture(m_renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(m_renderer);
}