
#include "Scene.h"

Scene::~Scene() = default;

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

            glm::vec3 color = GetSkyColor(ray);

            framebuffer.SetPixel(x, y, color);
        }
    }
}
