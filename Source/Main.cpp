#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"

#include <glm/glm.hpp>
#include <cstdlib>

glm::vec3 RayColor(const Ray& ray)
{
    // Normalize the ray direction.
    glm::vec3 direction = glm::normalize(ray.direction);

    // Remap the vertical direction to a range of 0 to 1.
    float t = 0.5f * (direction.y + 1.0f);

    // Define the white and sky blue colors.
    glm::vec3 white{ 1.0f, 1.0f, 1.0f };
    glm::vec3 skyBlue{ 0.5f, 0.7f, 1.0f };

    // Return the interpolated color.
    return (1.0f - t) * white + t * skyBlue;
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;
		Camera camera(static_cast<float>(WIDTH) / static_cast<float>(HEIGHT));

        // Clear the framebuffer to black.
        framebuffer.Clear();

        // Generate randomly positioned white pixels.
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                // Convert pixel coordinates to UV coordinates.
                glm::vec2 uv((x + 0.5f) / WIDTH, 1.0f - ((y + 0.5f) / HEIGHT));

                // Generate a ray using the camera.
                Ray ray = camera.GetRay(uv);

                // Calculate the color returned by the ray.
                glm::vec3 color = RayColor(ray);

                // Set the framebuffer pixel to the color.
                framebuffer.SetPixel(x, y, color);
            }
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}