/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/13 17:50:10 by qpupier          ###   ########lyon.fr   */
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
	glm::vec3	forward;
	glm::mat4	rotation;

	forward = glm::vec3();
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
		p->camera->rot_y += 0.001f;
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
		p->camera->rot_y -= 0.001f;
	rotation = glm::rotate(glm::mat4(1.0f), p->camera->rot_y, p->camera->up);
	p->camera->dir = rotation * glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		forward.z++;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		forward.x--;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		forward.z--;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		forward.x++;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		forward.y++;
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		forward.y--;
	if (glm::length(forward))
		p->camera->pos += rotation * glm::vec4(glm::normalize(forward), 1.0f) * CAMERA_SPEED;
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		p->camera->pos = glm::vec3(0.5f, 2.f, -5.0f);
}
