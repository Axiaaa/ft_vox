/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/14 14:32:00 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "ft_vox.hpp"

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
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		p->camera->pos.z += CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		p->camera->pos.x -= CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		p->camera->pos.z -= CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		p->camera->pos.x += CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		p->camera->pos.y += CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		p->camera->pos.y -= CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		p->camera->pos = glm::vec3(0.5f, 2.f, -5.0f);
}
