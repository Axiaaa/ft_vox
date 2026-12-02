#include "glm/fwd.hpp"
#include "Frustum.hpp"

class AABB {
	
	public : 
		glm::vec3 center{ 0.f, 0.f, 0.f };
		glm::vec3 chunk_extents{ 0.f, 0.f, 0.f };

		AABB() {};
		AABB(const glm::vec3& min, const glm::vec3& max) :
			center{ (max + min) * 0.5f },
			chunk_extents{ max.x - center.x, max.y - center.y, max.z - center.z }
		{}

		AABB(const glm::vec3& inCenter, float iI, float iJ, float iK)
			: center{ inCenter }, chunk_extents{ iI, iJ, iK }
		{}

		bool isOnOrForwardPlane(const Plane& plane) const;
		bool isOnFrustum(const Frustum& f) const;
};
