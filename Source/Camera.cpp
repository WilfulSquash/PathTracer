#include "Camera.h"

void Camera::SetView(const glm::vec3& eye, const glm::vec3& target, const glm::vec3& up)
{
	m_eye = eye;
	m_forward = glm::normalize(target - eye);
	m_right = glm::normalize(glm::cross(m_forward, up));
	m_up = glm::normalize(glm::cross(m_right, m_forward));

	CalculateViewport();
}

Ray Camera::GetRay(const glm::vec2& uv) const
{
	Ray ray;

	ray.origin = m_eye;
	ray.direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - m_eye;

	return ray;
}

void Camera::CalculateViewport()
{
	float theta = glm::radians(m_fov);

	float viewportHeight = 2.0f * glm::tan(theta * 0.5f);
	float viewportWidth = viewportHeight * m_aspectRatio;

	m_horizontal = m_right * viewportWidth;
	m_vertical = m_up * viewportHeight;

	m_lowerLeft = m_eye + m_forward
		- (m_horizontal * 0.5f)
		- (m_vertical * 0.5f);
}

void Camera::SetFieldOfView(float fov)
{
	m_fov = glm::clamp(fov, 1.0f, 179.0f);
	CalculateViewport();
}