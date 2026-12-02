#include "Framebuffer.h"

#include <algorithm>
#include <stdexcept>

Framebuffer::Framebuffer(SDL_Renderer* renderer, int width, int height)
    : m_width(width),
    m_height(height),
    m_pixels(width* height, SDL_Color{ 0, 0, 0, 255 })
{
    m_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    if (!m_texture)
        throw std::runtime_error(SDL_GetError());

    SDL_SetTextureBlendMode(m_texture, SDL_BLENDMODE_NONE);
}

Framebuffer::~Framebuffer()
{
    SDL_DestroyTexture(m_texture);
}

void Framebuffer::Clear(const glm::vec3& color)
{
    std::fill(m_pixels.begin(), m_pixels.end(), ToPixel(color));
}

void Framebuffer::SetPixel(int x, int y, const glm::vec3& color)
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)
        return;

    m_pixels[y * m_width + x] = ToPixel(color);
}

void Framebuffer::Update()
{
    SDL_UpdateTexture(
        m_texture,
        nullptr,
        m_pixels.data(),
        m_width * sizeof(SDL_Color)
    );
}

SDL_Color Framebuffer::ToPixel(glm::vec3 color)
{
    color = glm::clamp(color, 0.0f, 1.0f) * 255.0f;

    return {
        static_cast<Uint8>(color.r),
        static_cast<Uint8>(color.g),
        static_cast<Uint8>(color.b),
        255
    };
}