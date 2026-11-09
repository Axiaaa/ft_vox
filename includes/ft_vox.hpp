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

# include "VulkanApp.hpp"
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
