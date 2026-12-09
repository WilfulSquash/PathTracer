#pragma once

#include <vector>
#include <memory>
#include <glm/glm.hpp>

#include "Ray.h"
#include "Camera.h"
#include "Framebuffer.h"
#include "Object.h"

class Scene
{
public:
    void AddObject(std::unique_ptr<Object> object);
    Scene() = default;
    ~Scene();

    void SetSkyColor(const glm::vec3& skyTop, const glm::vec3& skyBottom)
    {
        m_skyTop = skyTop;
        m_skyBottom = skyBottom;
    }

    void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1);

private:
    glm::vec3 Trace(const Ray& ray, int depth);

    glm::vec3 GetSkyColor(const Ray& ray) const;

    std::vector<std::unique_ptr<Object>> m_objects;

    glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
    glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};
