#include "Material.h"
#include "Random.h"

#include <glm/glm.hpp>

bool Lambertian::Scatter(
    const Ray& incident,
    const HitRecord& hit,
    glm::vec3& attenuation,
    Ray& scattered
) const
{
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();

    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}


bool Metal::Scatter(
    const Ray& incident,
    const HitRecord& hit,
    glm::vec3& attenuation,
    Ray& scattered
) const
{
    glm::vec3 reflected = glm::reflect(
        glm::normalize(incident.direction),
        hit.normal
    );

    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    attenuation = m_albedo;

    return glm::dot(scattered.direction, hit.normal) > 0.0f;
}

static float Reflectance(float cosine, float refractionRatio)
{
    float r0 = (1.0f - refractionRatio) / (1.0f + refractionRatio);
    r0 = r0 * r0;

    return r0 + (1.0f - r0) * glm::pow((1.0f - cosine), 5.0f);
}

bool Dielectric::Scatter(
    const Ray& incident,
    const HitRecord& hit,
    glm::vec3& attenuation,
    Ray& scattered
) const
{
    glm::vec3 direction = glm::normalize(incident.direction);

    bool frontFace = glm::dot(direction, hit.normal) < 0.0f;

    glm::vec3 normal = frontFace ? hit.normal : -hit.normal;

    float refractionRatio = frontFace ?
        1.0f / m_refractiveIndex : m_refractiveIndex;

    float cosTheta = glm::clamp(
        glm::dot(-direction, normal), 0.0f, 1.0f
    );

    float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);

    bool cannotRefract = refractionRatio * sinTheta > 1.0f;

    glm::vec3 scatterDirection;

    if (cannotRefract ||
        Reflectance(cosTheta, refractionRatio) > Random::GetFloat())
    {
        scatterDirection = glm::reflect(direction, normal);
    }
    else
    {
        scatterDirection = glm::refract(
            direction, normal, refractionRatio
        );
    }

    scattered.origin = hit.point;
    scattered.direction = scatterDirection;

    attenuation = m_albedo;

    return true;
}
