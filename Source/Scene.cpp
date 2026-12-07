#include "Scene.h"
#include <utility>
#include <limits>

Scene::~Scene() = default;

void Scene::AddObject(std::unique_ptr<Object> object){m_objects.push_back(std::move(object));}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    glm::vec3 direction = glm::normalize(ray.direction);

    float t = 0.5f * (direction.y + 1.0f);

    return (1.0f - t) * m_skyBottom + t * m_skyTop;
}


void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            float u = (x + 0.5f) / framebuffer.GetWidth();
            float v = 1.0f - ((y + 0.5f) / framebuffer.GetHeight());

            glm::vec2 uv{ u, v };

            Ray ray = camera.GetRay(uv);

            // Track the closest intersection.
            HitRecord closestHit;
            bool hitAnything = false;

            float closestSoFar = std::numeric_limits<float>::infinity();

            // Test the ray against every object in the scene.
            for (const auto& object : m_objects)
            {
                HitRecord tempHit;

                if (object->Hit(ray, 0.001f, closestSoFar, tempHit))
                {
                    hitAnything = true;
                    closestSoFar = tempHit.t;
                    closestHit = tempHit;
                }
            }

            // Display the closest object's color or the sky.
            glm::vec3 color = hitAnything ? closestHit.color : GetSkyColor(ray);

            framebuffer.SetPixel(x, y, color);
        }
    }
}

