/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamerly <lcamerly@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/16 10:22:28 by lcamerly         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_vox.hpp"

void	mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
	static double	lastX = WIDTH * 0.5f;
	static double	lastY = HEIGHT * 0.5f;
	static bool		firstMouse = true;
	double			xoffset;
	double			yoffset;
	t_param*		p;

	p = static_cast<t_param*>(glfwGetWindowUserPointer(window));
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
	xoffset = xpos - lastX;
	yoffset = ypos - lastY;
	lastX = xpos;
	lastY = ypos;

	p->camera->yaw -= xoffset * 0.003f;
	p->camera->pitch -= yoffset * 0.003f;

	float max_pitch = M_PI_2 - EPSILON;
	if (p->camera->pitch > max_pitch)
		p->camera->pitch = max_pitch;
	if (p->camera->pitch < -max_pitch)
		p->camera->pitch = -max_pitch;
	handle_events(p, window);
}

void	key_callback(GLFWwindow *window, int key, int scancode, int action, \
		int mods)
{
	(void)scancode;
	(void)mods;
	if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE)
		glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void	handle_events(t_param *p, GLFWwindow *window)
{
	glm::vec3	forward;

	forward = glm::vec3();
	glm::vec3 d = {0.0f, 0.0f, 1.0f};
	glm::mat4 yaw   = glm::rotate(glm::mat4(1.0f), p->camera->yaw, p->camera->up);
	glm::mat4 pitch = glm::rotate(glm::mat4(1.0f), p->camera->pitch, glm::cross(d, p->camera->up));
	p->camera->dir = glm::vec3(yaw * pitch * glm::vec4(d, 1.f));
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		forward.z++;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		forward.x--;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		forward.z--;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		forward.x++;
	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		forward.y++;
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		forward.y--;
	if (glm::length(forward))
		p->camera->pos += yaw * glm::vec4(glm::normalize(forward), 0.0f) * CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
		p->camera->pos = glm::vec3(0.5f, 2.f, -5.0f);
		p->camera->pitch = 0.0f;
		p->camera->yaw = 0.0f;
	}
}
