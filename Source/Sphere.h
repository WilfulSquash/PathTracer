#pragma once

#include "Object.h"

class Sphere : public Object
{
public:
    Sphere(
        const glm::vec3& position,
        float radius,
        std::shared_ptr<Material> material
    ) :
        Object{ position, material },
        m_radius{ radius }
    {
    }

    bool Hit(
        const Ray& ray,
        float tMin,
        float tMax,
        HitRecord& hit
    ) const override;

private:
    float m_radius{ 1 };
};
