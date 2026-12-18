/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kunfandi <kunfandi@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:49:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/17 22:50:16 by kunfandi         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "VoxGui.hpp"
#include "ft_vox.hpp"
#include <GLFW/glfw3.h>

bool should_capture_mouse = true;
static bool firstMouse = true;
double lastX = 0, lastY = 0;


void	mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
	if (!should_capture_mouse)
			return;

	double			xoffset;
	double			yoffset;
	t_event_pointers*	event_pointers;
	Camera*			camera;

	event_pointers = static_cast<t_event_pointers*>(
		glfwGetWindowUserPointer(window));
	if (!event_pointers || !event_pointers->camera)
		return;
	camera = event_pointers->camera;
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
}

void	mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
	t_event_pointers*	event_pointers;

	(void)mods;
	if (!should_capture_mouse || button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
		return;
	event_pointers = static_cast<t_event_pointers*>(glfwGetWindowUserPointer(window));
	if (!event_pointers || !event_pointers->camera || !event_pointers->world || !event_pointers->vkApp)
		return;
	break_block(event_pointers->camera, *event_pointers->world, event_pointers->vkApp);
}

void	key_callback(GLFWwindow *window, int key, int scancode, int action, \
		int mods)
{
	(void)scancode;
	(void)mods;
	if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE)
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	if (action == GLFW_PRESS && key == GLFW_KEY_F3)
		VoxGui::ShouldDraw = !VoxGui::ShouldDraw;
	if (key == GLFW_KEY_LEFT_ALT && action != GLFW_REPEAT)
	{
		should_capture_mouse = (action == GLFW_RELEASE);
		glfwSetInputMode(window, GLFW_CURSOR,
			should_capture_mouse ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
		if (should_capture_mouse)
			firstMouse = true;
	}
}

void handle_scroll(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)xoffset;
    t_event_pointers* event_pointers = static_cast<t_event_pointers*>(
        glfwGetWindowUserPointer(window));
    if (!event_pointers || !event_pointers->camera)
        return;

    Camera* cam = event_pointers->camera;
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
	if (should_capture_mouse)
		camera->moveCamera(forward, glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS);
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		camera->restoreCamera();
}
