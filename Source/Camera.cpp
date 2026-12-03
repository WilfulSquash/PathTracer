#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // TODO: Set the ray origin.
    ray.origin = m_eye;

    // TODO: Calculate the ray direction.
    ray.direction = glm::normalize(m_lowerLeft + (uv.x * m_horizontal) + (uv.y * m_vertical) - m_eye);

    return ray;
}

void Camera::CalculateViewport()
{
    // TODO: Calculate the viewport dimensions.
    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * m_aspectRatio;

    // TODO: Calculate the horizontal viewport vector.
    m_horizontal = viewportWidth * m_right;

    // TODO: Calculate the vertical viewport vector.
    m_vertical = viewportHeight * m_up;

    // TODO: Calculate the lower-left viewport position.
    m_lowerLeft = m_eye - m_forward - (m_horizontal / 2.0f) - (m_vertical / 2.0f);
}