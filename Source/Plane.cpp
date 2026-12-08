#include "Plane.h"
#include "Intersection.h"

Plane::Plane(const glm::vec3& position, const glm::vec3& normal, const glm::vec3& color)
    : Object(position, color), m_normal(glm::normalize(normal))
{
}


bool Plane::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;

    // Check for a valid ray-plane intersection.
    if (!Intersection::RayPlane(ray, m_position, m_normal, tMin, tMax, t))
        return false;

    // Store the intersection parameter.
    hit.t = t;

    // Calculate the intersection point.
    hit.point = ray.At(t);

    // Store the plane's normal.
    hit.normal = m_normal;

    // Store the plane's color.
    hit.color = m_color;

    return true;
}