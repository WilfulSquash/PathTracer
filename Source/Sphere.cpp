#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;

    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
        return false;

    hit.t = t;

    hit.point = ray.At(t);

    hit.normal = (hit.point - m_position) / m_radius;

    hit.material = m_material;

    return true;
}
