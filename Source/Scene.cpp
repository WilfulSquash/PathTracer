#include "Scene.h"
#include "Random.h"

#include <utility>
#include <limits>
#include <algorithm>
#include <cstddef>

Scene::~Scene() = default;

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    glm::vec3 direction = glm::normalize(ray.direction);

    float t = 0.5f * (direction.y + 1.0f);

    return (1.0f - t) * m_skyBottom + t * m_skyTop;
}


glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
    // Stop tracing when the maximum bounce depth is reached.
    if (depth <= 0)
    {
        return glm::vec3{ 0.0f, 0.0f, 0.0f };
    }

    // Find the closest object intersected by this ray.
    HitRecord record;
    bool hit = false;

    float closest = std::numeric_limits<float>::infinity();

    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // If an object was hit, scatter the ray using its material.
    if (hit)
    {
        glm::vec3 attenuation;
        Ray scatter;

        if (record.material &&
            record.material->Scatter(ray, record, attenuation, scatter))
        {
            // Recursively trace the scattered ray.
            return attenuation * Trace(scatter, depth - 1);
        }

        // Return black if scattering fails.
        return glm::vec3{ 0.0f, 0.0f, 0.0f };
    }

    // Return the sky color if nothing was hit.
    return GetSkyColor(ray);
}

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    // Make sure there is at least one sample.
    numSamples = std::max(size_t(1), numSamples);

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // Accumulate the color contributions for this pixel.
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };

            for (size_t i = 0; i < numSamples; i++)
            {
                // Get a random location within the pixel.
                glm::vec2 offset{
                    Random::GetFloat(),
                    Random::GetFloat()
                };

                // Convert pixel coordinates to normalized UV coordinates.
                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());

                glm::vec2 uv{ u, v };

                // Generate a ray from the camera through the viewport.
                Ray ray = camera.GetRay(uv);

                // Trace the ray with a maximum depth of five bounces.
                color += Trace(ray, 5);
            }

            // Average the accumulated sample colors.
            glm::vec3 pixelColor = color / static_cast<float>(numSamples);

            // Set the framebuffer pixel.
            framebuffer.SetPixel(x, y, pixelColor);
        }
    }
}