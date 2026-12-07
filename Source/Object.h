#pragma once

#include "Ray.h"
#include <glm/glm.hpp>

class Object
{
public:
    Object(const glm::vec3& position, const glm::vec3& color) :
        m_position{ position },
        m_color{ color }
    {
    }

    virtual ~Object() = default;

    virtual bool Hit(
        const Ray& ray,
        float tMin,
        float tMax,
        HitRecord& hit
    ) const = 0;

protected:
    glm::vec3 m_position{};
    glm::vec3 m_color{ 1, 1, 1 };
};
