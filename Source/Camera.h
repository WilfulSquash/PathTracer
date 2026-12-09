#pragma once

#include <glm/glm.hpp>
#include "Ray.h"

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) : m_aspectRatio{ aspectRatio }{CalculateViewport();}

	void SetView(const glm::vec3& eye, const glm::vec3& target, const glm::vec3& up = {0.0f, 1.0f, 0.0f});

	Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

	glm::vec3 m_eye{ 0, 0, 0 };
	float m_aspectRatio{ 1.0f };
	float m_fov{ 90.0f }; // Field of view in degrees

	glm::vec3 m_forward{0.0f, 0.0f, -1.0f}; // TODO: forward vector use -1 for z
	glm::vec3 m_up{0.0f, 1.0f, 0.0f}; // TODO: up vector
	glm::vec3 m_right{1.0f, 0.0f, 0.0f}; // TODO: right vector

	glm::vec3 m_lowerLeft{ 0 };
	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
};