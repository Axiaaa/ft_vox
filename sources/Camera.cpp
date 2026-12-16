/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 11:59:05 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/20 11:34:36 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "Camera.hpp"
#include "VoxGui.hpp"

// Getters

glm::vec3	Camera::getPos(void) const
{
	return (this->_pos);
}

glm::vec3	Camera::getDir(void) const
{
	return (this->_dir);
}

glm::vec3	Camera::getUp(void) const
{
	return (this->_up);
}

float	Camera::getYaw(void) const
{
	return (this->_yaw);
}

float	Camera::getPitch(void) const
{
	return (this->_pitch);
}

float	Camera::getDeltaTime(void) const
{
	 return (this->_deltatime);
}

float	Camera::getFov(void) const
{
	 return (this->_fov);
}

// Setters

void	Camera::setPos(glm::vec3 pos)
{
	this->_pos = pos;
}

void	Camera::setDir(glm::vec3 dir)
{
	this->_dir = dir;
}

void	Camera::setUp(glm::vec3 up)
{
	this->_up = up;
}

void	Camera::setYaw(float yaw)
{
	this->_yaw = yaw;
}

void	Camera::setPitch(float pitch)
{
	this->_pitch = pitch;
}

void	Camera::setDeltaTime(float deltatime)
{
	this->_deltatime = deltatime;
}

void	Camera::setFov(float fov)
{
	this->_fov = fov;
}

// Methods

void	Camera::updateCameraVectors(double xoffset, double yoffset)
{
	this->_yaw -= xoffset * SENSITIVITY;
	this->_pitch -= yoffset * SENSITIVITY;
	float limit = glm::radians(89.0f);
	if (this->_pitch >  limit) this->_pitch =  limit;
	if (this->_pitch < -limit) this->_pitch = -limit;
	if (this->_yaw >  glm::two_pi<float>()) this->_yaw -= glm::two_pi<float>();
	if (this->_yaw < -glm::two_pi<float>()) this->_yaw += glm::two_pi<float>();
	// TODO: Reset yaw to 0 when it reaches 2 * PI or -2 * PI
}

void	Camera::restoreCamera(void)
{
	this->_pos = DEFAULT_POS;
	this->_dir = DEFAULT_DIR;
	this->_up = DEFAULT_UP;
	this->_pitch = 0;
	this->_yaw = 0;
}

void	Camera::moveCamera(glm::vec3 forward, bool turbo)
{
	glm::mat4	mat_identity(1);
	glm::mat4	mat_yaw(glm::rotate(mat_identity, this->_yaw, this->_up));
	glm::mat4	mat_pitch(glm::rotate(mat_identity, this->_pitch, glm::cross(DEFAULT_DIR, this->_up)));

	this->_dir = mat_yaw * mat_pitch * glm::vec4(DEFAULT_DIR, 1);
	if (glm::length(forward))
		this->_pos += glm::normalize(mat_yaw * glm::vec4(forward, 1)) * static_cast<float>(turbo ? VoxGui::speed : SPEED) * _deltatime;
}

Frustum::Frustum(Plane topFace, Plane bottomFace, Plane rightFace,
                 Plane leftFace, Plane farFace, Plane nearFace)
    : topFace(topFace), bottomFace(bottomFace), rightFace(rightFace),
      leftFace(leftFace), farFace(farFace), nearFace(nearFace) {}


