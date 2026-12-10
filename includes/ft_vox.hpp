/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vox.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:00:49 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/10 18:05:38 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLFW_INCLUDE_VULKAN
# define GLFW_INCLUDE_VULKAN
# include <GLFW/glfw3.h>
#endif

#ifndef FT_VOX_HPP
# define FT_VOX_HPP


# include <vector>
# include <map>

# include "VulkanApp.hpp"
# include "Camera.hpp"

# define PROJECT_NAME "Ft_vox"
# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2
# define BASE 150

const unsigned long long int SEED = 123456;

const std::vector<std::string> TEXTURE_PATHS = {
	"assets/textures/water.png",
	"assets/minecraft/assets/minecraft/textures/block/blue_ice.png",
	"assets/textures/dirt.png",
	"assets/textures/grass_block_side.png",
	"assets/blocks/grass_top.png",
	"assets/textures/basalt_side.png",
	"assets/minecraft/assets/minecraft/textures/block/sand.png",
	"assets/minecraft/assets/minecraft/textures/block/snow.png",
	"assets/minecraft/assets/minecraft/textures/block/grass_block_snow.png",
	"assets/textures/carved_pumpkin.png",
};

typedef enum	e_texture
{
	TEXTURE_WATER,
	TEXTURE_ICE,
	TEXTURE_DIRT,
	TEXTURE_GRASS_SIDE,
	TEXTURE_GRASS_TOP,
	TEXTURE_BASALT,
	TEXTURE_SAND,
	TEXTURE_SNOW_TOP,
	TEXTURE_SNOW_SIDE,
	TEXTURE_PUMPKIN
}	t_texture;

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
	AIR,
	VOXEL_WATER,
	VOXEL_ICE,
	VOXEL_DIRT,
	VOXEL_GRASS,
	VOXEL_GRASS_SNOW,
	VOXEL_BASALT,
	VOXEL_SAND,
	VOXEL_SNOW,
	VOXEL_PUMPKIN
}	t_voxel_type;

inline const std::vector<std::vector<unsigned char>>	voxelsTextures = {
	{}, // Air
	{TEXTURE_WATER, TEXTURE_WATER, TEXTURE_WATER, TEXTURE_WATER, TEXTURE_WATER, TEXTURE_WATER}, // Water
	{TEXTURE_ICE, TEXTURE_ICE, TEXTURE_ICE, TEXTURE_ICE, TEXTURE_ICE, TEXTURE_ICE}, // Ice
	{TEXTURE_DIRT, TEXTURE_DIRT, TEXTURE_DIRT, TEXTURE_DIRT, TEXTURE_DIRT, TEXTURE_DIRT}, // Dirt
	{TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_DIRT, TEXTURE_GRASS_TOP}, // Grass
	{TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_GRASS_SIDE, TEXTURE_DIRT, TEXTURE_SNOW_TOP}, // Grass with snow on top
	{TEXTURE_BASALT, TEXTURE_BASALT, TEXTURE_BASALT, TEXTURE_BASALT, TEXTURE_BASALT, TEXTURE_BASALT}, // Basalt
	{TEXTURE_SAND, TEXTURE_SAND, TEXTURE_SAND, TEXTURE_SAND, TEXTURE_SAND, TEXTURE_SAND}, // Sand
	{TEXTURE_SNOW_SIDE, TEXTURE_SNOW_SIDE, TEXTURE_SNOW_SIDE, TEXTURE_SNOW_SIDE, TEXTURE_DIRT, TEXTURE_SNOW_TOP}, // Snow
	{TEXTURE_PUMPKIN, TEXTURE_PUMPKIN, TEXTURE_PUMPKIN, TEXTURE_PUMPKIN, TEXTURE_PUMPKIN, TEXTURE_PUMPKIN}  // Pumpkin
};
inline const int nb_textures = voxelsTextures.size() - 2;

typedef enum e_biome
{
	BIOME_FROZEN_OCEAN,
	BIOME_OCEAN,
	BIOME_TUNDRA,
	BIOME_SNOWY_PLAINS,
	BIOME_SNOWY_TAIGA,
	BIOME_DESERT,
	BIOME_PLAINS,
	BIOME_FOREST,
	BIOME_SAVANNA,
	BIOME_JUNGLE,
	BIOME_FROZEN_PEAKS,
	BIOME_SNOWY_MOUNTAINS,
	BIOME_SNOWY_TAIGA_MOUNTAINS,
	BIOME_ROCKY_MOUNTAINS,
	BIOME_MOUNTAINS,
	BIOME_FORESTED_MOUNTAINS,
	BIOME_BADLANDS,
	BIOME_JUNGLE_MOUNTAINS
}	t_biome;

const std::map<std::string, float> noises_frequencies = {{"continental", 0.001f}, {"temperature", 0.002f}, {"humidity", 0.004f}};
const std::map<t_biome, std::tuple<float, int>> biome_parameters =
{
	{BIOME_FROZEN_OCEAN, {0, 0}},
	{BIOME_OCEAN, {0, 0}},
	{BIOME_TUNDRA, {0.02f, 20}},
	{BIOME_SNOWY_PLAINS, {0.02f, 25}},
	{BIOME_SNOWY_TAIGA, {0.02f, 30}},
	{BIOME_DESERT, {0.01f, 10}},
	{BIOME_PLAINS, {0.03f, 25}},
	{BIOME_FOREST, {0.02f, 30}},
	{BIOME_SAVANNA, {0.02f, 30}},
	{BIOME_JUNGLE, {0.02f, 30}},
	{BIOME_FROZEN_PEAKS, {0.02f, 30}},
	{BIOME_SNOWY_MOUNTAINS, {0.02f, 30}},
	{BIOME_SNOWY_TAIGA_MOUNTAINS, {0.02f, 30}},
	{BIOME_ROCKY_MOUNTAINS, {0.05f, 100}},
	{BIOME_MOUNTAINS, {0.05f, 100}},
	{BIOME_FORESTED_MOUNTAINS, {0.05f, 100}},
	{BIOME_BADLANDS, {0.02f, 30}},
	{BIOME_JUNGLE_MOUNTAINS, {0.05f, 100}}
};

extern bool			framebufferResized;

void	mouse_callback(GLFWwindow *window, double xpos, double ypos);
void	key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
void	handle_events(Camera* camera, GLFWwindow *window);
void	handle_scroll(GLFWwindow *window, double xoffset, double yoffset);


std::vector<char> readFile(const std::string& filename);

class	ft_vox
{
	private:
		GLFWwindow*	_window;
		Camera*		_camera;
		VulkanApp*	_vkApp;
		double		_lastTime;
		double		_fpsTime;
		int			_frameCount;
		double		_deltaTime;


		void	initWindow();
		void	mainLoop();
		void	initVulkan();
		void	initImGui();

		void ChunkUpdate(glm::ivec2 relative_pos, World& world, Camera* cam);

		static void	framebufferResizeCallback(GLFWwindow* window, int width, int height);

	public:
		ft_vox();
		~ft_vox();

		void run();
};

#endif
