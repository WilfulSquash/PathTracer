#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"

#include <memory>

int main()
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
    Camera camera(static_cast<float>(WIDTH) / static_cast<float>(HEIGHT));

    Scene scene;

    // Large red
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 },
        1.0f,
        glm::vec3{ 1, 0, 0 }
    ));

    // Yellow sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1, 0, -7 },
        1.5f,
        glm::vec3{ 1, 1, 0 }
    ));

    // Green sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1.5f, 0, -5 },
        0.8f,
        glm::vec3{ 0, 1, 0 }
    ));

    // Blue sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.5f, 0, -5 },
        0.8f,
        glm::vec3{ 0, 0, 1 }
    ));

	// Cyan plane
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0, -1, 0 },
        glm::vec3{ 0, 1, 0 },
        glm::vec3{ 0, 1, 1 }
    ));

    bool quit = false;
    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) quit = true;
        }

        if (quit) break;

        framebuffer.Clear();

        scene.Render(framebuffer, camera);

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }
    return 0;
}
