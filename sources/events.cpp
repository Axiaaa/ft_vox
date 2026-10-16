/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/16 14:46:30 by qpupier          ###   ########lyon.fr   */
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
	Camera*		camera;

	camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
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
	camera->updateCameraVectors(xoffset, yoffset);
	handle_events(camera, window);
}

void	key_callback(GLFWwindow *window, int key, int scancode, int action, \
		int mods)
{
	(void)scancode;
	(void)mods;
	if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE)
		glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void	handle_events(Camera* camera, GLFWwindow *window)
{
	glm::vec3	forward;

	forward = glm::vec3();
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
	std::cout << "Forward: " << forward.x << ", " << forward.y << ", " << forward.z << std::endl;
	camera->rotateCamera();
	camera->moveCamera(forward, glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS);
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		camera->restoreCamera();
}
