#include "Intersection.h"
#include <glm/ext/scalar_constants.hpp>
namespace Intersection
{
	bool RaySphere(const Ray& ray, const glm::vec3& center, float radius, float
		tMin, float tMax, float& t)
	{
		// compute direction vector (ray origin - sphere center)
		glm::vec3 oc = ray.origin - center;
		// quadratic coefficients for ray–sphere intersection
		// a coefficient is a number that multiplies a variable in a mathematicalexpression
			// for example: 3x + 5 <= the coefficient of x is 3
			float a = glm::dot(ray.direction, ray.direction);
		float b = 2 * glm::dot(ray.direction, oc);
		float c = glm::dot(oc, oc) - (radius * radius);
		// discriminant tells us how many real intersection points exist :
		// discriminant => b² - 4ac
		// b² = (b * b)
		float discriminant = (b * b) - (4 * a * c);
		// discriminant of quadratic: < 0 no hit, = 0 tangent (one hit), > 0 two hits
			if (discriminant >= 0)
			{
				// quadratic formula gives possible ray–sphere intersection distances.
				// t = (-b ± sqrt(discriminant)) / (2a)
				// solve quadratic for the nearest intersection: t = (-b -sqrt(discriminant)) / (2a)
					// use the smaller root first (closest hit along the ray).
					t = (-b - sqrt(discriminant)) / (2 * a);
				if (t > tMin && t < tMax)
				{
					return true;
				}
				// if the nearest root wasn't valid, check the second one: t = (-b +sqrt(discriminant)) / (2a)
					// this is the farther intersection point where the ray exits thesphere.
					t = (-b + sqrt(discriminant)) / (2 * a);
				if (t > tMin && t < tMax)
				{
					return true;
				}
			}
		return false;
	}
	bool RayPlane(const Ray& ray, const glm::vec3& point, const glm::vec3& normal,
		float tMin, float tMax, float& t)
	{
		// check dot product of ray direction and plane normal, if result is 0 then ray direction is parallel to plane
			// the dot product is 0 if the two vectors are perpendicular (90 degrees)
			float denominator = glm::dot(ray.direction, normal);
		if (std::abs(denominator) < glm::epsilon<float>())
		{
			return false; // ray direction and plane parallel, no intersection
		}
		// Solve for t in the ray–plane intersection equation:
		// (planePoint - rayOrigin) · planeNormal
		// t = ----------------------------------------
		// rayDirection · planeNormal
		//
		// t represents the distance along the ray where it hits the plane.
		// A positive t means the plane is in front of the ray; negative t
		// means the ray is pointing away from the plane.
		t = glm::dot(point - ray.origin, normal) / denominator;
		//if (t < 0) return false;
		// return true if within distance bounds
		return (t > tMin && t < tMax);
	}
	bool RayTriangle(const Ray& ray, const glm::vec3& v1, const glm::vec3& v2,
		const glm::vec3& v3, float tMin, float tMax, float& t)
	{
		// set edges of the triangle
		glm::vec3 edge1 = v2 - v1;
		glm::vec3 edge2 = v3 - v1;
		// calculate perpendicular vector, determine how aligned the ray is with the triangle plane
			glm::vec3 pvec = glm::cross(ray.direction, edge2);
		float determinant = glm::dot(pvec, edge1);
		// if determinant is less than 0 then ray is hitting back of triangle
		// if determinant is 0 then ray is parallel to triangle surface
		if (determinant < 0 || std::abs(determinant) < 0.00001f)
		{
			return false;
		}
		// inverse determinant
		float invDet = 1 / determinant;
		// create direction vector from the triangle first vertex to the ray origin
		glm::vec3 tvec = ray.origin - v1;
		// Calculate u parameter for barycentric coordinates
		float u = glm::dot(tvec, pvec) * invDet;
		// Check if u is outside the bounds of the triangle, no intersection
		if (u < 0 || u > 1)
		{
			return false;
		}
		// Calculate qvec, a vector perpendicular to both tvec and edge1, used to find the v parameter
			glm::vec3 qvec = glm::cross(tvec, edge1);
		// Calculate v parameter for barycentric coordinates
		float v = glm::dot(qvec, ray.direction) * invDet;
		// Check if v is outside the bounds or if u + v exceeds 1, no intersection
		if (v < 0 || u + v > 1)
		{
			return false;
		}
		// Calculate intersection distance and check range
		t = glm::dot(edge2, qvec) * invDet;
		if (t > tMin && t < tMax)
		{
			return true;
		}
		return false;
	}
}