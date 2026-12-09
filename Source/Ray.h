#pragma once
#include <glm/glm.hpp>
#include <memory>

struct Ray
{
    glm::vec3 origin;
    glm::vec3 direction;

    Ray() = default;
    Ray(const glm::vec3& origin, const glm::vec3& direction) :
        origin{ origin },
        direction{ direction }
    {
    }

    glm::vec3 At(float t) const { return *this * t; }
    glm::vec3 operator * (float t) const { return origin + direction * t; }
};


struct HitRecord
{
    glm::vec3 point;
    glm::vec3 normal;
    float t;
    std::shared_ptr<class Material> material;
};

