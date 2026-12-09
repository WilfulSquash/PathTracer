#include "Material.h"
#include "Random.h"

#include <glm/glm.hpp>

// Lambertian diffuse scattering.
bool Lambertian::Scatter(
    const Ray& incident,
    const HitRecord& hit,
    glm::vec3& attenuation,
    Ray& scattered
) const
{
    // Set direction using the surface normal and a random unit vector.
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();

    // Prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    // Set the scattered ray.
    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    // Set attenuation to the material's color.
    attenuation = m_albedo;

    return true;
}


// Metal reflection with adjustable fuzziness.
bool Metal::Scatter(
    const Ray& incident,
    const HitRecord& hit,
    glm::vec3& attenuation,
    Ray& scattered
) const
{
    // Calculate the perfect reflection vector.
    glm::vec3 reflected = glm::reflect(
        glm::normalize(incident.direction),
        hit.normal
    );

    // Add randomness based on the fuzz value.
    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    // Prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    // Set the scattered ray.
    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    // Set attenuation to the material's color.
    attenuation = m_albedo;

    // Only accept rays traveling away from the surface.
    return glm::dot(scattered.direction, hit.normal) > 0.0f;
}
