#pragma once

#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include <vector>

class Framebuffer
{
public:
    Framebuffer(SDL_Renderer* renderer, int width, int height);
    ~Framebuffer();

    void Clear(const glm::vec3& color = glm::vec3(0.0f));
    void SetPixel(int x, int y, const glm::vec3& color);
    void Update();

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

    SDL_Texture* GetTexture() const { return m_texture; }

private:
    static SDL_Color ToPixel(glm::vec3 color);

    int m_width;
    int m_height;

    std::vector<SDL_Color> m_pixels;
    SDL_Texture* m_texture = nullptr;
};