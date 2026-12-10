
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
    camera.SetView(glm::vec3{ 0, 3, 3 }, glm::vec3{ 0, 0, -7 });

    Scene scene;

    auto redMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0.8f, 0.1f, 0.1f }
    );

    auto greenMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0.1f, 0.8f, 0.1f }
    );

    auto cyanMaterial = std::make_shared<Lambertian>(
        glm::vec3{ 0.2f, 0.7f, 0.8f }
    );

    auto metalMaterial = std::make_shared<Metal>(
        glm::vec3{ 0.8f, 0.8f, 0.8f },
        0.05f
    );

    auto glassMaterial = std::make_shared<Dielectric>(
        glm::vec3{ 1.0f, 1.0f, 1.0f },
        1.50f
    );

    auto tintedGlassMaterial = std::make_shared<Dielectric>(
        glm::vec3{ 0.5f, 0.8f, 1.0f },
        1.33f
    );

    auto whiteLightMaterial = std::make_shared<Emissive>(
        glm::vec3{ 1.0f, 1.0f, 1.0f },
        5.0f
    );

    auto redLightMaterial = std::make_shared<Emissive>(
        glm::vec3{ 1.0f, 0.1f, 0.1f },
        3.0f
    );

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -3.0f, 0.0f, -7.0f },
        1.0f,
        redMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -5.0f, 0.0f, -8.0f },
        1.0f,
        greenMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1.0f, 0.0f, -7.0f },
        1.0f,
        metalMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.0f, 0.0f, -7.0f },
        1.0f,
        glassMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 3.0f, 0.0f, -8.0f },
        1.0f,
        tintedGlassMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -2.0f, 3.0f, -7.0f },
        0.7f,
        whiteLightMaterial
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 2.0f, 2.5f, -6.0f },
        0.5f,
        redLightMaterial
    ));

    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0.0f, -1.0f, 0.0f },
        glm::vec3{ 0.0f, 1.0f, 0.0f },
        cyanMaterial
    ));
    scene.Render(framebuffer, camera, 25);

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

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}