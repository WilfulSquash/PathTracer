#define GLM_ENABLE_EXPERIMENTAL

#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"
#include "Random.h"

#include <glm/gtx/color_space.hpp>
#include <memory>
#include <vector>

glm::vec3 RandomHSVColor() {return glm::rgbColor(glm::vec3{Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f});}

int main()
{
    constexpr int WIDTH = 1280;
    constexpr int HEIGHT = 720;

    Renderer renderer;

    if (!renderer.Initialize("PathTracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    Camera camera(static_cast<float>(WIDTH) / static_cast<float>(HEIGHT));
    camera.SetFieldOfView(60.0f);
    camera.SetView(glm::vec3{ 0.0f, 3.0f, 5.5f }, glm::vec3{ 0.0f, 0.0f, -6.0f });

    Scene scene;
    scene.SetSkyColor(glm::vec3{ 0.10f, 0.12f, 0.30f }, glm::vec3{ 0.65f, 0.38f, 0.48f });

    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.28f, 0.32f, 0.42f });
    auto diffuseMaterial = std::make_shared<Lambertian>(glm::rgbColor(glm::vec3{ 185.0f, 0.85f, 0.85f }));
    auto metalMaterial = std::make_shared<Metal>(glm::vec3{ 0.85f, 0.65f, 0.30f }, 0.05f);
    auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.50f);
    auto tintedGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.65f, 0.85f, 1.0f }, 1.33f);
    auto mainLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 0.85f, 0.65f }, 6.0f);
    auto secondaryLightMaterial = std::make_shared<Emissive>(glm::vec3{ 0.35f, 0.45f, 1.0f },4.0f);
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.5f, 0.0f, -6.0f }, 1.0f, diffuseMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 0.0f, -6.0f }, 1.0f, metalMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.5f, 0.0f, -6.0f }, 1.0f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 4.0f, -0.65f, -9.0f }, 0.35f, tintedGlassMaterial));

	//This one tool a while to get right, but I think it looks good now. 
    // I had to make sure the spheres didn't overlap and that they were all above the ground plane.
    std::vector<glm::vec4> occupiedPositions =
    {
        { -2.5f,  0.0f,  -6.0f, 1.0f },
        {  0.0f,  0.0f,  -6.0f, 1.0f },
        {  2.5f,  0.0f,  -6.0f, 1.0f },
        {  4.0f, -0.65f, -9.0f, 0.35f },

        {  0.0f,  3.0f,  -6.0f, 0.55f },
        { -4.0f,  1.5f,  -8.0f, 0.35f }
    };

    constexpr int SPHERE_COUNT = 120;
    constexpr int MAX_ATTEMPTS = 50;

    for (int i = 0; i < SPHERE_COUNT; i++)
    {
        bool placed = false;

        for (int attempt = 0; attempt < MAX_ATTEMPTS && !placed; attempt++)
        {
            float radius = Random::GetFloat(0.12f, 0.35f);

            glm::vec3 position{Random::GetFloat(-9.0f, 9.0f), -1.0f + radius, Random::GetFloat(-19.0f, -2.0f)};

            bool overlapping = false;

            for (const auto& occupied : occupiedPositions)
            {
                glm::vec3 otherPosition{occupied.x, occupied.y, occupied.z};

                float minimumDistance = radius + occupied.w + 0.10f;

                if (glm::length(position - otherPosition) < minimumDistance)
                {
                    overlapping = true;
                    break;
                }
            }

            if (overlapping) continue;

            float chooseMaterial = Random::GetFloat();

            std::shared_ptr<Material> sphereMaterial;

            if (chooseMaterial < 0.70f)
            {
                sphereMaterial = std::make_shared<Lambertian>(RandomHSVColor());
            }
            else if (chooseMaterial < 0.85f)
            {
                glm::vec3 albedo{Random::GetFloat(0.5f, 1.0f), Random::GetFloat(0.5f, 1.0f), Random::GetFloat(0.5f, 1.0f)};

                float fuzz = Random::GetFloat(0.0f, 0.5f);

                sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
            }
            else if (chooseMaterial < 0.90f)
            {
                sphereMaterial = std::make_shared<Dielectric>(RandomHSVColor(), Random::GetFloat(1.3f, 1.6f));
            }
            else
            {
                sphereMaterial = std::make_shared<Emissive>(RandomHSVColor(), Random::GetFloat(2.0f, 5.0f));
            }

            scene.AddObject(std::make_unique<Sphere>(position, radius, sphereMaterial));

            occupiedPositions.push_back(glm::vec4{position.x, position.y, position.z, radius});

            placed = true;
        }
    }

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -6.0f }, 0.55f, mainLightMaterial));

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -4.0f, 1.5f, -8.0f }, 0.35f,secondaryLightMaterial));

    scene.Render(framebuffer, camera, 150);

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
