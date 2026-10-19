/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamerly <lcamerly@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 11:59:22 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/19 10:23:03 by lcamerly         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CAMERA_HPP
# define CAMERA_HPP

# include "glm_inc.hpp"

# define FOV 80
# define NEAR 0.1f
# define FAR 1000.f
# define SPEED 0.001f// TODO: Must be 1 cube per second
# define MAX_SPEED 20 * SPEED
# define SENSITIVITY 0.003f
# define DEFAULT_POS glm::vec3(0.5f, -2.f, -5.0f)// [ ] Should be (0, 0, 0)
# define DEFAULT_DIR glm::vec3(0.0f, 0.0f, 1.0f)
# define DEFAULT_UP glm::vec3(0.0f, -1.0f, 0.0f)
# define EPSILON 0.00001f

class Camera
{
	private:
		// Members
		glm::vec3	_pos;
		glm::vec3	_dir;
		glm::vec3	_up;
		float		_yaw;
		float		_pitch;
		float		_deltatime;

	public:
		// Constructor
		Camera(void): _pos(DEFAULT_POS), _dir(DEFAULT_DIR), _up(DEFAULT_UP), _yaw(0), _pitch(0) {};

		// Destructor
		~Camera(void) {};

		// Getters
		glm::vec3	getPos(void) const;
		glm::vec3	getDir(void) const;
		glm::vec3	getUp(void) const;
		float		getYaw(void) const;
		float		getPitch(void) const;
		float		getDeltaTime(void) const;

		// Setters
		void		setPos(glm::vec3 pos);
		void		setDir(glm::vec3 dir);
		void		setUp(glm::vec3 up);
		void		setYaw(float yaw);
		void		setPitch(float pitch);
		void		setDeltaTime(float deltatime);

		// Methods
		void		updateCameraVectors(double xoffset, double yoffset);
		void		restoreCamera(void);
		void		moveCamera(glm::vec3 forward, bool turbo=false);
};

#endif
