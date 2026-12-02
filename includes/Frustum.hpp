#ifndef FRUSTUM_HPP
# define FRUSTUM_HPP

#include "Plane.hpp"

class Frustum
{
	public :
		Frustum(Plane topFace, Plane bottomFace, Plane rightFace, Plane leftFace,
				Plane farFace, Plane nearFace);

		Plane getTopFace()		const { return topFace; }
		Plane getBottomFace()	const { return bottomFace; }
		Plane getRightFace()	const { return rightFace; }
		Plane getLeftFace()		const { return leftFace; }
		Plane getFarFace()		const { return farFace; }
		Plane getNearFace()		const { return nearFace; }

	private: 
		Plane topFace;
		Plane bottomFace;

		Plane rightFace;
		Plane leftFace;

		Plane farFace;
		Plane nearFace;

};

#endif