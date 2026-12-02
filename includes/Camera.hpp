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
#include "Frustum.hpp"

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

		Frustum frustumFromMatrix(VkExtent2D extent)
		{
			const glm::mat4 m = this->getProjMatrix(extent) * getViewMatrix();
			auto row = [&](int i) { return glm::vec4(m[0][i], m[1][i], m[2][i], m[3][i]); };


			return Frustum(
				Plane(row(3) - row(1)),   // top
				Plane(row(3) + row(1)),   // bottom
				Plane(row(3) - row(0)),   // right
				Plane(row(3) + row(0)),   // left
				Plane(row(3) - row(2)),   // far
				Plane(row(2))             // near
			);
		}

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
