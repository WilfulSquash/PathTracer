#pragma once
#include "Ray.h"
#include <glm/glm.hpp>
namespace Intersection
{
	bool RaySphere(const Ray& ray, const glm::vec3& center, float radius, float
		tMin, float tMax, float& t);
	bool RayPlane(const Ray& ray, const glm::vec3& point, const glm::vec3& normal,
		float tMin, float tMax, float& t);
	bool RayTriangle(const Ray& ray, const glm::vec3& v1, const glm::vec3& v2,
		const glm::vec3& v3, float tMin, float tMax, float& t);
}