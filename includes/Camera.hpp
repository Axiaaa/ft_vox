/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qp_upier <qp_upier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 11:59:22 by qp_upier           #+#    #+#             */
/*   _updated: 2026/10/20 11:37:19 by qp_upier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CAMERA_HPP
# define CAMERA_HPP

#include "glm/fwd.hpp"
# include "glm_inc.hpp"
#include <vulkan/vulkan_core.h>

# define FOV 80
# define NEAR 0.1f
# define FAR 1000.f
# define SPEED 1
# define MAX_SPEED 20 * SPEED
# define SENSITIVITY 0.003f
# define DEFAULT_POS glm::vec3(0, -4.2f, 0)
# define DEFAULT_DIR glm::vec3(0.0f, 0.0f, 1.0f)
# define DEFAULT_UP glm::vec3(0.0f, -1.0f, 0.0f)
# define EPSILON 0.001f

// struct Plane
// {
// 	Plane(const glm::vec3& p1, const glm::vec3& norm) : normal(glm::normalize(norm)), distance(glm::dot(normal, p1)) {}

//   // unit vector
//   glm::vec3 normal = {0.f, 1.f, 0.f};
//   // distance from origin to the nearest point in the plane
//   float distance = 0.f;

//   float getSignedDistanceToPlane(const glm::vec3& point) const
//   {
//       return glm::dot(normal, point) - distance;
//   }
// };

// struct Frustum
// {
//   Frustum(Plane topFace, Plane bottomFace, Plane rightFace, Plane leftFace,
//           Plane farFace, Plane nearFace);

//   Plane topFace;
//   Plane bottomFace;

//   Plane rightFace;
//   Plane leftFace;

//   Plane farFace;
//   Plane nearFace;

// };

// struct AABB {
//     glm::vec3 center{ 0.f, 0.f, 0.f };
//     glm::vec3 extents{ 0.f, 0.f, 0.f };

//     AABB() {};
//     AABB(const glm::vec3& min, const glm::vec3& max) :
//         center{ (max + min) * 0.5f },
//         extents{ max.x - center.x, max.y - center.y, max.z - center.z }
//     {}

//     AABB(const glm::vec3& inCenter, float iI, float iJ, float iK)
//         : center{ inCenter }, extents{ iI, iJ, iK }
//     {}

//     bool isOnOrForwardPlane(const Plane& plane) const
//     {
//         const float r = extents.x * std::abs(plane.normal.x) +
//                 extents.y * std::abs(plane.normal.y) + extents.z * std::abs(plane.normal.z);

//         return -r <= plane.getSignedDistanceToPlane(center);
//     }

//     bool isOnFrustum(const Frustum& f) const
//     {
//         return isOnOrForwardPlane(f.leftFace)   &&
//                isOnOrForwardPlane(f.rightFace)  &&
//                isOnOrForwardPlane(f.topFace)    &&
//                isOnOrForwardPlane(f.bottomFace) &&
//                isOnOrForwardPlane(f.nearFace)   &&
//                isOnOrForwardPlane(f.farFace);
//     }
// };


class Camera
{
	private:
		// Members
		glm::vec3	_pos;
		glm::vec3	_dir;
		glm::vec3	_up;
		glm::vec3	_right;
		float		_yaw;
		float		_pitch;
		float		_deltatime;
		float		_fov;

	public:
		// Constructor
		Camera(void): _pos(DEFAULT_POS), _fov(FOV), _dir(DEFAULT_DIR), _right(glm::normalize(glm::cross(_dir, _up))), _up(DEFAULT_UP), _yaw(0), _pitch(0) {};

		// Destructor
		~Camera(void) {};

		// Getters
		glm::vec3	getPos(void) const;
		glm::vec3	getDir(void) const;
		glm::vec3	getUp(void) const;
		float		getYaw(void) const;
		float		getPitch(void) const;
		float		getDeltaTime(void) const;
		float		getFov(void) const;

		// Setters
		void		setPos(glm::vec3 pos);
		void		setDir(glm::vec3 dir);
		void		setUp(glm::vec3 up);
		void		setYaw(float yaw);
		void		setPitch(float pitch);
		void		setDeltaTime(float deltatime);
		void		setFov(float fov);

		// Methods
		void		updateCameraVectors(double xoffset, double yoffset);
		void		restoreCamera(void);
		void		moveCamera(glm::vec3 forward, bool turbo=false);

		// Frustum frustumFromMatrix(VkExtent2D extent)
		// {
		// 	const glm::mat4 m = this->getProjMatrix(extent) * getViewMatrix();
		//     auto row = [&](int i) { return glm::vec4(m[0][i], m[1][i], m[2][i], m[3][i]); };

		//     auto makePlane = [](glm::vec4 p)
		//     {
		//         const float len = glm::length(glm::vec3(p));
		//         p /= len;
		//         Plane pl(glm::vec3(0.f), glm::vec3(p));
		//         pl.distance = -p.w;       // your Plane uses dot(n, x) - distance
		//         return pl;
		//     };

		//     return Frustum(
		//         makePlane(row(3) - row(1)),   // top
		//         makePlane(row(3) + row(1)),   // bottom
		//         makePlane(row(3) - row(0)),   // right
		//         makePlane(row(3) + row(0)),   // left
		//         makePlane(row(3) - row(2)),   // far
		//         makePlane(row(2))             // near (Vulkan depth is 0..1)
		//     );
		// }

		glm::mat4 getViewMatrix() const
		{
    		return glm::lookAt(_pos, _pos + _dir, _up);
		}

		glm::mat4 getProjMatrix(VkExtent2D extent) const
		{
			glm::mat4 proj = glm::perspective(glm::radians(_fov),
			                                    extent.width / (float)extent.height,
			                                    NEAR, FAR);
			return proj;
		}
};

#endif
