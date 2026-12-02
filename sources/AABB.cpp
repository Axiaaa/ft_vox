#include "AABB.hpp"

bool AABB::isOnOrForwardPlane(const Plane& plane) const
{
	const float r = glm::dot(chunk_extents, glm::abs(plane.getNormal()));

	return plane.getSignedDistanceToPlane(center) > -r;
}


bool AABB::isOnFrustum(const Frustum& f) const
{
	return	isOnOrForwardPlane(f.getLeftFace())   &&
			isOnOrForwardPlane(f.getRightFace())  &&
			isOnOrForwardPlane(f.getTopFace())    &&
			isOnOrForwardPlane(f.getBottomFace()) &&
			isOnOrForwardPlane(f.getNearFace())   &&
			isOnOrForwardPlane(f.getFarFace());
}