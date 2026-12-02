#include "glm_inc.hpp"

class Plane
{
	public: 
		Plane(glm::vec4 equation) : _equation(equation), _normal(glm::vec3(_equation[0], _equation[1], _equation[2])) {}

		float getSignedDistanceToPlane(const glm::vec3& point) const;

		const glm::vec4 getEquation() const { return _equation; }
		const glm::vec3 getNormal() const { return _normal; }

	private:
		glm::vec4 _equation;
		glm::vec3 _normal;

};