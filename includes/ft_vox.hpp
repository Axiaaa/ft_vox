/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vox.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:00:49 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/15 17:44:03 by qpupier          ###   ########lyon.fr   */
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

# define PROJECT_NAME "Ft_vox"
# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2
# define FOV 60
# define NEAR 0.1f
# define FAR 100.f
# define CAMERA_SPEED 0.001f
# define EPSILON 0.00001f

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


struct Vertex {// TODO: Temporary
	glm::vec3 pos;
	glm::vec3 color;
	glm::vec2 texCoord;

	static VkVertexInputBindingDescription getBindingDescription() {
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(Vertex);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

		return bindingDescription;
	}

	static std::array<VkVertexInputAttributeDescription, 3> getAttributeDescriptions() {
		std::array<VkVertexInputAttributeDescription, 3> attributeDescriptions{};

		attributeDescriptions[0].binding = 0;
		attributeDescriptions[0].location = 0;
		attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(Vertex, pos);

		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[1].offset = offsetof(Vertex, color);

		attributeDescriptions[2].binding = 0;
		attributeDescriptions[2].location = 2;
		attributeDescriptions[2].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[2].offset = offsetof(Vertex, texCoord);

		return attributeDescriptions;
	}

	bool operator==(const Vertex& other) const {
		return pos == other.pos && color == other.color && texCoord == other.texCoord;
	}
};


class ft_vox
{
private:
	/* data */
public:
	ft_vox(/* args */);
	~ft_vox();
};




#endif
