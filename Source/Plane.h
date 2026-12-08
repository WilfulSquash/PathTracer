#pragma once

#include "Object.h"
#include <glm/glm.hpp>

class Plane : public Object
{
public:
    // Default constructor
    Plane() = default;

    // Parameterized constructor
    Plane(const glm::vec3& position, const glm::vec3& normal, const glm::vec3& color);

    // Ray intersection function
    bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& record) const override;

private:
    glm::vec3 m_normal{ 0, 1, 0 };
};
