#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;

    // Check for a valid ray-sphere intersection.
    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
        return false;

    // Store the intersection parameter.
    hit.t = t;

    // Calculate the intersection point.
    hit.point = ray.At(t);

    // Calculate the surface normal.
    hit.normal = (hit.point - m_position) / m_radius;

    // Store the sphere's material.
    hit.material = m_material;

    return true;
}
