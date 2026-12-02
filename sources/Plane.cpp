#include "Plane.hpp"

float Plane::getSignedDistanceToPlane(const glm::vec3& point) const
{
	return glm::dot(_normal, point) + _equation[3];
}