#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"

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
	camera.SetView(glm::vec3{ 0, 3, 3 }, glm::vec3{ 0, 0, 0 });
    Scene scene;

    // Create diffuse materials.
    auto redMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 1, 0, 0 }
    );

    auto yellowMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 1, 1, 0 }
    );

    auto greenMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0, 1, 0 }
    );

    auto blueMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0, 0, 1 }
    );

    auto cyanMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0, 1, 1 }
    );

    // Create a reflective metal material.
    auto metalMaterial = std::make_shared<Metal>(
        glm::vec3{ 0.8f, 0.8f, 0.8f },
        0.2f
    );

    // Large red sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 },
        1.0f,
        redMaterial
    ));

    // Yellow sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1, 0, -7 },
        1.5f,
        yellowMaterial
    ));

    // Green sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1.5f, 0, -5 },
        0.8f,
        greenMaterial
    ));

    // Blue sphere
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.5f, 0, -5 },
        0.8f,
        metalMaterial
    ));

    // Cyan plane
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0, -1, 0 },
        glm::vec3{ 0, 1, 0 },
        cyanMaterial
    ));

    // Render the scene using 50 samples per pixel.
    scene.Render(framebuffer, camera, 1);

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

        // Scene is already rendered, so don't clear the framebuffer.
        // framebuffer.Clear();

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}
