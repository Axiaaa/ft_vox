/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamerly <lcamerly@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/18 07:35:20 by lcamerly         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "VoxGui.hpp"
#include "ft_vox.hpp"
#include <GLFW/glfw3.h>

bool should_capture_mouse = true;
static bool firstMouse = true;


void	mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
	if (!should_capture_mouse)
			return;

	static double	lastX = WIDTH * 0.5f;
	static double	lastY = HEIGHT * 0.5f;
	static bool		firstMouse = true;
	double			xoffset;
	double			yoffset;
	Camera*			camera;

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
	if (action == GLFW_PRESS && key == GLFW_KEY_F3)
	{
		VoxGui::ShouldDraw = !VoxGui::ShouldDraw;
		should_capture_mouse = !should_capture_mouse;
		glfwSetInputMode(window, GLFW_CURSOR, should_capture_mouse ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	}
}

void handle_scroll(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)xoffset;
    Camera *cam = (Camera *)glfwGetWindowUserPointer(window);
    if (!cam) return;

	float fov = cam->getFov();
    cam->setFov(fov -= yoffset);   // -= so scrolling up zooms in
    if (cam->getFov() < 1.0f)
        cam->setFov(1.0f);
    if (cam->getFov() > 130.0f)
        cam->setFov(130.0f);
}

void	handle_events(Camera* camera, GLFWwindow *window)
{
	glm::vec3	forward({});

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
	camera->moveCamera(forward, glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS);
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		camera->restoreCamera();
}
