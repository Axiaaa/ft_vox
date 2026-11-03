/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vox.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:00:49 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/03 16:49:20 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLFW_INCLUDE_VULKAN
# define GLFW_INCLUDE_VULKAN
# include <GLFW/glfw3.h>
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
# include <memory>

struct Vertex;

# include "Vulkan.hpp"
# include "Camera.hpp"

# define PROJECT_NAME "Ft_vox"
# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2

const std::string MODEL_PATH = "viking_room.obj";
const std::vector<std::string> TEXTURE_PATHS = {
	"assets/textures/dirt.png",
	"assets/textures/grass_block_side.png",
	"assets/textures/basalt_side.png",
	"assets/textures/carved_pumpkin.png",
};

typedef enum e_faces
{
	FRONT,
	RIGHT,
	BACK,
	LEFT,
	TOP,
	BOTTOM
}	t_faces;

typedef enum e_voxel_type
{
	VOXEL_DIRT,
	VOXEL_GRASS,
	VOXEL_BASALT,
}	t_voxel_type;

const std::vector<std::vector<unsigned char>>	voxelsTextures = {
	{0, 0, 0, 0, 0, 0}, // Dirt
	{1, 1, 1, 1, 0, 0}, // Grass
	{2, 2, 2, 2, 2, 2}, // Basalt
};

extern bool			framebufferResized;

void	mouse_callback(GLFWwindow *window, double xpos, double ypos);
void	key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
void	handle_events(Camera* camera, GLFWwindow *window);

struct	Vertex
{
	glm::vec3	pos;
	glm::vec3	color;
	glm::vec2	texCoord;
	uint32_t	texIndex;

	static VkVertexInputBindingDescription getBindingDescription() {
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(Vertex);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

		return bindingDescription;
	}

	static std::array<VkVertexInputAttributeDescription, 4> getAttributeDescriptions() {
		std::array<VkVertexInputAttributeDescription, 4> attributeDescriptions{};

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

		attributeDescriptions[3].binding = 0;
		attributeDescriptions[3].location = 3;
		attributeDescriptions[3].format = VK_FORMAT_R32_UINT;
		attributeDescriptions[3].offset = offsetof(Vertex, texIndex);

		return attributeDescriptions;
	}

	bool operator==(const Vertex& other) const {
		return pos == other.pos && color == other.color && texCoord == other.texCoord && texIndex == other.texIndex;
	}
};

namespace std {
	template<> struct hash<Vertex> {
		size_t operator()(Vertex const& vertex) const {
			return ((hash<glm::vec3>()(vertex.pos) ^ (hash<glm::vec3>()(vertex.color) << 1)) >> 1) ^ (hash<glm::vec2>()(vertex.texCoord) << 1);
		}
	};
}

std::vector<char> readFile(const std::string& filename);

class	ft_vox
{
	private:
		GLFWwindow*	_window;
		VulkanApp*	_vkApp;
		double		_lastTime;
		double		_fpsTime;
		int			_frameCount;
		double		_deltaTime;

		void	initWindow();
		void	mainLoop();
		void	initVulkan();
		
		static void	framebufferResizeCallback(GLFWwindow* window, int width, int height);

	public:
		ft_vox();
		~ft_vox();

		void run();
};

#endif
