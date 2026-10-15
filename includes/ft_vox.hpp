/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vox.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:00:49 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/14 12:18:21 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLFW_INCLUDE_VULKAN
# define GLFW_INCLUDE_VULKAN
# include <GLFW/glfw3.h>
#endif

#ifndef GLM_FORCE_RADIANS
# define GLM_FORCE_RADIANS
#endif

#ifndef GLM_FORCE_DEPTH_ZERO_TO_ONE
# define GLM_FORCE_DEPTH_ZERO_TO_ONE
#endif

#ifndef GLM_ENABLE_EXPERIMENTAL
# define GLM_ENABLE_EXPERIMENTAL
# include "glm/glm.hpp"
# include "glm/gtc/matrix_transform.hpp"
# include "glm/gtx/hash.hpp"
#endif

#ifndef FT_VOX_HPP
# define FT_VOX_HPP

# include <iostream>
# include <fstream>
# include <stdexcept>
# include <algorithm>
# include <chrono>
# include <vector>
# include <cstring>
# include <cstdlib>
# include <cstdint>
# include <limits>
# include <array>
# include <optional>
# include <set>
# include <unordered_map>
# include <tuple>

# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2
# define FOV 60
# define NEAR 0.1f
# define FAR 100.f
# define CAMERA_SPEED 0.001f

typedef struct s_camera
{
	glm::vec3	pos;
	glm::vec3	dir;
	glm::vec3	up;
	float		yaw;
	float		pitch;
} t_camera;

typedef struct s_param
{
	t_camera *camera;
}t_param;

void	mouse_callback(GLFWwindow *window, double xpos, double ypos);
void	key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
void	handle_events(t_param *p, GLFWwindow *window);

#endif
