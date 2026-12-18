/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   biomes.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:33:38 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/17 15:18:27 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef BIOMES_HPP
# define BIOMES_HPP

# include <map>
# include <string>
#include "./glm_inc.hpp"

# include "defines.hpp"

typedef enum	e_texture: uint8_t
{
	TEXTURE_WATER,
	TEXTURE_ICE,
	TEXTURE_DIRT,
	TEXTURE_GRASS_SIDE,
	TEXTURE_GRASS_TOP,
	TEXTURE_ROCK,
	TEXTURE_SNOW,
	TEXTURE_DIRT_SNOW,
	TEXTURE_STONE,
	TEXTURE_GRAVEL,
	TEXTURE_BASALT,
	TEXTURE_SAND,
	TEXTURE_SAND_STONE_TOP,
	TEXTURE_SAND_STONE_SIDE,
	TEXTURE_SAND_STONE_BOTTOM,
	TEXTURE_RED_SAND,
	TEXTURE_TERRACOTTA,
	TEXTURE_TERRACOTTA_ORANGE,
	TEXTURE_TERRACOTTA_RED,
	TEXTURE_TERRACOTTA_YELLOW,
	TEXTURE_TERRACOTTA_WHITE,
	TEXTURE_TERRACOTTA_BROWN,
	TEXTURE_TERRACOTTA_LIGHT_GRAY,
	TEXTURE_PODZOL_TOP,
	TEXTURE_PODZOL_SIDE,
	TEXTURE_TREE_TOP,
	TEXTURE_TREE_SIDE,
	TEXTURE_LEAVES,
	TEXTURE_AZALEA,
	TEXTURE_PUMPKIN_TOP,
	TEXTURE_PUMPKIN_SIDE,
	TEXTURE_CACTUS_TOP,
	TEXTURE_CACTUS_SIDE,
	TEXTURE_CACTUS_BOTTOM,
	TEXTURE_LILY_PAD,
	TEXTURE_UNUSED
}	t_texture;

const std::map<t_texture, std::string> TEXTURE_PATHS = {
	{TEXTURE_WATER, "assets/textures/water.png"},
	{TEXTURE_ICE, "assets/minecraft/assets/minecraft/textures/block/blue_ice.png"},
	{TEXTURE_DIRT, "assets/textures/dirt.png"},
	{TEXTURE_GRASS_SIDE, "assets/textures/grass_block_side.png"},
	{TEXTURE_GRASS_TOP, "assets/blocks/grass_top.png"},
	{TEXTURE_SNOW, "assets/minecraft/assets/minecraft/textures/block/snow.png"},
	{TEXTURE_DIRT_SNOW, "assets/minecraft/assets/minecraft/textures/block/grass_block_snow.png"},
	{TEXTURE_STONE, "assets/minecraft/assets/minecraft/textures/block/stone.png"},
	{TEXTURE_GRAVEL, "assets/minecraft/assets/minecraft/textures/block/gravel.png"},
	{TEXTURE_BASALT, "assets/textures/basalt_side.png"},
	{TEXTURE_SAND, "assets/minecraft/assets/minecraft/textures/block/sand.png"},
	{TEXTURE_SAND_STONE_TOP, "assets/minecraft/assets/minecraft/textures/block/sandstone_top.png"},
	{TEXTURE_SAND_STONE_SIDE, "assets/minecraft/assets/minecraft/textures/block/sandstone.png"},
	{TEXTURE_SAND_STONE_BOTTOM, "assets/minecraft/assets/minecraft/textures/block/sandstone_bottom.png"},
	{TEXTURE_RED_SAND, "assets/minecraft/assets/minecraft/textures/block/red_sand.png"},
	{TEXTURE_TERRACOTTA, "assets/minecraft/assets/minecraft/textures/block/terracotta.png"},
	{TEXTURE_TERRACOTTA_ORANGE, "assets/minecraft/assets/minecraft/textures/block/orange_terracotta.png"},
	{TEXTURE_TERRACOTTA_RED, "assets/minecraft/assets/minecraft/textures/block/red_terracotta.png"},
	{TEXTURE_TERRACOTTA_YELLOW, "assets/minecraft/assets/minecraft/textures/block/yellow_terracotta.png"},
	{TEXTURE_TERRACOTTA_WHITE, "assets/minecraft/assets/minecraft/textures/block/white_terracotta.png"},
	{TEXTURE_TERRACOTTA_BROWN, "assets/minecraft/assets/minecraft/textures/block/brown_terracotta.png"},
	{TEXTURE_TERRACOTTA_LIGHT_GRAY, "assets/minecraft/assets/minecraft/textures/block/light_gray_terracotta.png"},
	{TEXTURE_PODZOL_TOP, "assets/minecraft/assets/minecraft/textures/block/podzol_top.png"},
	{TEXTURE_PODZOL_SIDE, "assets/minecraft/assets/minecraft/textures/block/podzol_side.png"},
	{TEXTURE_TREE_TOP, "assets/minecraft/assets/minecraft/textures/block/oak_log_top.png"},
	{TEXTURE_TREE_SIDE, "assets/minecraft/assets/minecraft/textures/block/oak_log.png"},
	{TEXTURE_LEAVES, "assets/textures/feuille.png"},
	{TEXTURE_AZALEA, "assets/minecraft/assets/minecraft/textures/block/azalea_top.png"},
	{TEXTURE_PUMPKIN_TOP, "assets/minecraft/assets/minecraft/textures/block/pumpkin_top.png"},
	{TEXTURE_PUMPKIN_SIDE, "assets/minecraft/assets/minecraft/textures/block/pumpkin_side.png"},
	{TEXTURE_CACTUS_TOP, "assets/minecraft/assets/minecraft/textures/block/cactus_top.png"},
	{TEXTURE_CACTUS_SIDE, "assets/minecraft/assets/minecraft/textures/block/cactus_side.png"},
	{TEXTURE_CACTUS_BOTTOM, "assets/minecraft/assets/minecraft/textures/block/cactus_bottom.png"},
	{TEXTURE_LILY_PAD, "assets/textures/lily_pad.png"},
	{TEXTURE_UNUSED, "assets/minecraft/assets/minecraft/textures/block/pumpkin_side.png"},
};

typedef enum e_face: uint8_t
{
	FRONT,
	RIGHT,
	BACK,
	LEFT,
	BOTTOM,
	TOP
}	t_face;

typedef enum e_voxel_type: uint8_t
{
	AIR,
	VOXEL_WATER,
	VOXEL_ICE,
	VOXEL_DIRT,
	VOXEL_GRASS,
	VOXEL_STONE,
	VOXEL_SNOW,
	VOXEL_DIRT_SNOW,
	VOXEL_STONE_SNOW,
	VOXEL_GRAVEL,
	VOXEL_BASALT,
	VOXEL_SAND,
	VOXEL_SAND_STONE,
	VOXEL_RED_SAND,
	VOXEL_TERRACOTTA,
	VOXEL_TERRACOTTA_ORANGE,
	VOXEL_TERRACOTTA_RED,
	VOXEL_TERRACOTTA_YELLOW,
	VOXEL_TERRACOTTA_WHITE,
	VOXEL_TERRACOTTA_BROWN,
	VOXEL_TERRACOTTA_LIGHT_GRAY,
	VOXEL_PODZOL,
	VOXEL_TREE,
	VOXEL_LEAVES,
	VOXEL_AZALEA,
	VOXEL_PUMPKIN,
	VOXEL_CACTUS_TOP,
	VOXEL_CACTUS_BOTTOM,
	VOXEL_LILY_PAD
}	t_voxel_type;

inline const std::map<t_voxel_type, std::map<t_face, t_texture>>	voxelsTextures = {
	{
		VOXEL_WATER,
		{
			{FRONT, TEXTURE_WATER},
			{RIGHT, TEXTURE_WATER},
			{BACK, TEXTURE_WATER},
			{LEFT, TEXTURE_WATER},
			{TOP, TEXTURE_WATER},
			{BOTTOM, TEXTURE_WATER}
		}
	},
	{
		VOXEL_ICE,
		{
			{FRONT, TEXTURE_ICE},
			{RIGHT, TEXTURE_ICE},
			{BACK, TEXTURE_ICE},
			{LEFT, TEXTURE_ICE},
			{TOP, TEXTURE_ICE},
			{BOTTOM, TEXTURE_ICE}
		}
	},
	{
		VOXEL_DIRT,
		{
			{FRONT, TEXTURE_DIRT},
			{RIGHT, TEXTURE_DIRT},
			{BACK, TEXTURE_DIRT},
			{LEFT, TEXTURE_DIRT},
			{TOP, TEXTURE_DIRT},
			{BOTTOM, TEXTURE_DIRT}
		}
	},
	{
		VOXEL_GRASS,
		{
			{FRONT, TEXTURE_GRASS_SIDE},
			{RIGHT, TEXTURE_GRASS_SIDE},
			{BACK, TEXTURE_GRASS_SIDE},
			{LEFT, TEXTURE_GRASS_SIDE},
			{TOP, TEXTURE_GRASS_TOP},
			{BOTTOM, TEXTURE_DIRT}
		}
	},
	{
		VOXEL_SNOW,
		{
			{FRONT, TEXTURE_SNOW},
			{RIGHT, TEXTURE_SNOW},
			{BACK, TEXTURE_SNOW},
			{LEFT, TEXTURE_SNOW},
			{TOP, TEXTURE_SNOW},
			{BOTTOM, TEXTURE_SNOW}
		}
	},
	{
		VOXEL_DIRT_SNOW,
		{
			{FRONT, TEXTURE_DIRT_SNOW},
			{RIGHT, TEXTURE_DIRT_SNOW},
			{BACK, TEXTURE_DIRT_SNOW},
			{LEFT, TEXTURE_DIRT_SNOW},
			{TOP, TEXTURE_SNOW},
			{BOTTOM, TEXTURE_DIRT}
		}
	},
	{
		VOXEL_STONE,
		{
			{FRONT, TEXTURE_STONE},
			{RIGHT, TEXTURE_STONE},
			{BACK, TEXTURE_STONE},
			{LEFT, TEXTURE_STONE},
			{TOP, TEXTURE_STONE},
			{BOTTOM, TEXTURE_STONE}
		}
	},
	{
		VOXEL_STONE_SNOW,
		{
			{FRONT, TEXTURE_STONE},
			{RIGHT, TEXTURE_STONE},
			{BACK, TEXTURE_STONE},
			{LEFT, TEXTURE_STONE},
			{TOP, TEXTURE_SNOW},
			{BOTTOM, TEXTURE_STONE}
		}
	},
	{
		VOXEL_GRAVEL,
		{
			{FRONT, TEXTURE_GRAVEL},
			{RIGHT, TEXTURE_GRAVEL},
			{BACK, TEXTURE_GRAVEL},
			{LEFT, TEXTURE_GRAVEL},
			{TOP, TEXTURE_GRAVEL},
			{BOTTOM, TEXTURE_GRAVEL}
		}
	},
	{
		VOXEL_RED_SAND,
		{
			{FRONT, TEXTURE_RED_SAND},
			{RIGHT, TEXTURE_RED_SAND},
			{BACK, TEXTURE_RED_SAND},
			{LEFT, TEXTURE_RED_SAND},
			{TOP, TEXTURE_RED_SAND},
			{BOTTOM, TEXTURE_RED_SAND}
		}
	},
	{
		VOXEL_TERRACOTTA,
		{
			{FRONT, TEXTURE_TERRACOTTA},
			{RIGHT, TEXTURE_TERRACOTTA},
			{BACK, TEXTURE_TERRACOTTA},
			{LEFT, TEXTURE_TERRACOTTA},
			{TOP, TEXTURE_TERRACOTTA},
			{BOTTOM, TEXTURE_TERRACOTTA}
		}
	},
	{
		VOXEL_TERRACOTTA_ORANGE,
		{
			{FRONT, TEXTURE_TERRACOTTA_ORANGE},
			{RIGHT, TEXTURE_TERRACOTTA_ORANGE},
			{BACK, TEXTURE_TERRACOTTA_ORANGE},
			{LEFT, TEXTURE_TERRACOTTA_ORANGE},
			{TOP, TEXTURE_TERRACOTTA_ORANGE},
			{BOTTOM, TEXTURE_TERRACOTTA_ORANGE}
		}
	},
	{
		VOXEL_TERRACOTTA_RED,
		{
			{FRONT, TEXTURE_TERRACOTTA_RED},
			{RIGHT, TEXTURE_TERRACOTTA_RED},
			{BACK, TEXTURE_TERRACOTTA_RED},
			{LEFT, TEXTURE_TERRACOTTA_RED},
			{TOP, TEXTURE_TERRACOTTA_RED},
			{BOTTOM, TEXTURE_TERRACOTTA_RED}
		}
	},
	{
		VOXEL_TERRACOTTA_YELLOW,
		{
			{FRONT, TEXTURE_TERRACOTTA_YELLOW},
			{RIGHT, TEXTURE_TERRACOTTA_YELLOW},
			{BACK, TEXTURE_TERRACOTTA_YELLOW},
			{LEFT, TEXTURE_TERRACOTTA_YELLOW},
			{TOP, TEXTURE_TERRACOTTA_YELLOW},
			{BOTTOM, TEXTURE_TERRACOTTA_YELLOW}
		}
	},
	{
		VOXEL_TERRACOTTA_WHITE,
		{
			{FRONT, TEXTURE_TERRACOTTA_WHITE},
			{RIGHT, TEXTURE_TERRACOTTA_WHITE},
			{BACK, TEXTURE_TERRACOTTA_WHITE},
			{LEFT, TEXTURE_TERRACOTTA_WHITE},
			{TOP, TEXTURE_TERRACOTTA_WHITE},
			{BOTTOM, TEXTURE_TERRACOTTA_WHITE}
		}
	},
	{
		VOXEL_TERRACOTTA_BROWN,
		{
			{FRONT, TEXTURE_TERRACOTTA_BROWN},
			{RIGHT, TEXTURE_TERRACOTTA_BROWN},
			{BACK, TEXTURE_TERRACOTTA_BROWN},
			{LEFT, TEXTURE_TERRACOTTA_BROWN},
			{TOP, TEXTURE_TERRACOTTA_BROWN},
			{BOTTOM, TEXTURE_TERRACOTTA_BROWN}
		}
	},
	{
		VOXEL_TERRACOTTA_LIGHT_GRAY,
		{
			{FRONT, TEXTURE_TERRACOTTA_LIGHT_GRAY},
			{RIGHT, TEXTURE_TERRACOTTA_LIGHT_GRAY},
			{BACK, TEXTURE_TERRACOTTA_LIGHT_GRAY},
			{LEFT, TEXTURE_TERRACOTTA_LIGHT_GRAY},
			{TOP, TEXTURE_TERRACOTTA_LIGHT_GRAY},
			{BOTTOM, TEXTURE_TERRACOTTA_LIGHT_GRAY}
		}
	},
	{
		VOXEL_BASALT,
		{
			{FRONT, TEXTURE_BASALT},
			{RIGHT, TEXTURE_BASALT},
			{BACK, TEXTURE_BASALT},
			{LEFT, TEXTURE_BASALT},
			{TOP, TEXTURE_BASALT},
			{BOTTOM, TEXTURE_BASALT}
		}
	},
	{
		VOXEL_SAND,
		{
			{FRONT, TEXTURE_SAND},
			{RIGHT, TEXTURE_SAND},
			{BACK, TEXTURE_SAND},
			{LEFT, TEXTURE_SAND},
			{TOP, TEXTURE_SAND},
			{BOTTOM, TEXTURE_SAND}
		}
	},
	{
		VOXEL_SAND_STONE,
		{
			{FRONT, TEXTURE_SAND_STONE_SIDE},
			{RIGHT, TEXTURE_SAND_STONE_SIDE},
			{BACK, TEXTURE_SAND_STONE_SIDE},
			{LEFT, TEXTURE_SAND_STONE_SIDE},
			{TOP, TEXTURE_SAND_STONE_TOP},
			{BOTTOM, TEXTURE_SAND_STONE_BOTTOM}
		}
	},
	{
		VOXEL_PODZOL,
		{
			{FRONT, TEXTURE_PODZOL_SIDE},
			{RIGHT, TEXTURE_PODZOL_SIDE},
			{BACK, TEXTURE_PODZOL_SIDE},
			{LEFT, TEXTURE_PODZOL_SIDE},
			{TOP, TEXTURE_PODZOL_TOP},
			{BOTTOM, TEXTURE_DIRT}
		}
	},
	{
		VOXEL_TREE,
		{
			{FRONT, TEXTURE_TREE_SIDE},
			{RIGHT, TEXTURE_TREE_SIDE},
			{BACK, TEXTURE_TREE_SIDE},
			{LEFT, TEXTURE_TREE_SIDE},
			{TOP, TEXTURE_TREE_TOP},
			{BOTTOM, TEXTURE_TREE_TOP}
		}
	},
	{
		VOXEL_LEAVES,
		{
			{FRONT, TEXTURE_LEAVES},
			{RIGHT, TEXTURE_LEAVES},
			{BACK, TEXTURE_LEAVES},
			{LEFT, TEXTURE_LEAVES},
			{TOP, TEXTURE_LEAVES},
			{BOTTOM, TEXTURE_LEAVES}
		}
	},
	{
		VOXEL_AZALEA,
		{
			{FRONT, TEXTURE_AZALEA},
			{RIGHT, TEXTURE_AZALEA},
			{BACK, TEXTURE_AZALEA},
			{LEFT, TEXTURE_AZALEA},
			{TOP, TEXTURE_AZALEA},
			{BOTTOM, TEXTURE_AZALEA}
		}
	},
	{
		VOXEL_PUMPKIN, 
		{
			{FRONT, TEXTURE_PUMPKIN_SIDE},
			{RIGHT, TEXTURE_PUMPKIN_SIDE},
			{BACK, TEXTURE_PUMPKIN_SIDE},
			{LEFT, TEXTURE_PUMPKIN_SIDE},
			{TOP, TEXTURE_PUMPKIN_TOP},
			{BOTTOM, TEXTURE_PUMPKIN_TOP}
		}
	},
	{
		VOXEL_CACTUS_TOP,
		{
			{FRONT, TEXTURE_CACTUS_SIDE},
			{RIGHT, TEXTURE_CACTUS_SIDE},
			{BACK, TEXTURE_CACTUS_SIDE},
			{LEFT, TEXTURE_CACTUS_SIDE},
			{TOP, TEXTURE_CACTUS_TOP},
			{BOTTOM, TEXTURE_CACTUS_BOTTOM}
		}
	},
	{
		VOXEL_CACTUS_BOTTOM,
		{
			{FRONT, TEXTURE_CACTUS_SIDE},
			{RIGHT, TEXTURE_CACTUS_SIDE},
			{BACK, TEXTURE_CACTUS_SIDE},
			{LEFT, TEXTURE_CACTUS_SIDE},
			{TOP, TEXTURE_CACTUS_BOTTOM},
			{BOTTOM, TEXTURE_CACTUS_BOTTOM}
		}
	},
	{
		VOXEL_LILY_PAD,
		{
			{FRONT, TEXTURE_WATER},
			{RIGHT, TEXTURE_WATER},
			{BACK, TEXTURE_WATER},
			{LEFT, TEXTURE_WATER},
			{TOP, TEXTURE_LILY_PAD},
			{BOTTOM, TEXTURE_WATER}
		}
	}
};

inline const int nb_textures = voxelsTextures.size() - 2;

typedef enum	e_noise_type: uint8_t
{
	NOISE_CAVES,
	NOISE_CONTINENTAL,
	NOISE_TEMPERATURE,
	NOISE_HUMIDITY
}	t_noise_type;

const std::map<t_noise_type, float> noises_frequencies = {
	{NOISE_CONTINENTAL, 0.0005f},
	{NOISE_TEMPERATURE, 0.001f},
	{NOISE_HUMIDITY, 0.002f}
	// {NOISE_CONTINENTAL, 0.001f},
	// {NOISE_TEMPERATURE, 0.002f},
	// {NOISE_HUMIDITY, 0.003f}
};

typedef enum e_biome: uint8_t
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

const std::map<t_biome, std::string> BIOME_NAMES = {
	{BIOME_FROZEN_OCEAN, "Frozen Ocean"},
	{BIOME_OCEAN, "Ocean"},
	{BIOME_TUNDRA, "Tundra"},
	{BIOME_SNOWY_PLAINS, "Snowy Plains"},
	{BIOME_SNOWY_TAIGA, "Snowy Taiga"},
	{BIOME_DESERT, "Desert"},
	{BIOME_PLAINS, "Plains"},
	{BIOME_FOREST, "Forest"},
	{BIOME_SAVANNA, "Savanna"},
	{BIOME_JUNGLE, "Jungle"},
	{BIOME_FROZEN_PEAKS, "Frozen Peaks"},
	{BIOME_SNOWY_MOUNTAINS, "Snowy Mountains"},
	{BIOME_SNOWY_TAIGA_MOUNTAINS, "Snowy Taiga Mountains"},
	{BIOME_ROCKY_MOUNTAINS, "Rocky Mountains"},
	{BIOME_MOUNTAINS, "Mountains"},
	{BIOME_FORESTED_MOUNTAINS, "Forested Mountains"},
	{BIOME_BADLANDS, "Badlands"},
	{BIOME_JUNGLE_MOUNTAINS, "Jungle Mountains"}
};

const std::map<t_biome, std::tuple<float, int>> biome_parameters =
{
	{BIOME_FROZEN_OCEAN, {0, 0}},
	{BIOME_OCEAN, {0, 0}},
	{BIOME_TUNDRA, {0.012f, 5}},
	{BIOME_SNOWY_PLAINS, {0.01f, 7}},
	{BIOME_SNOWY_TAIGA, {0.015f, 10}},
	{BIOME_DESERT, {0.08f, 5}},
	{BIOME_PLAINS, {0.01f, 8}},
	{BIOME_FOREST, {0.015f, 12}},
	{BIOME_SAVANNA, {0.012f, 9}},
	{BIOME_JUNGLE, {0.02f, 15}},
	{BIOME_FROZEN_PEAKS, {0.035f, 65}},
	{BIOME_SNOWY_MOUNTAINS, {0.025f, 45}},
	{BIOME_SNOWY_TAIGA_MOUNTAINS, {0.02f, 35}},
	{BIOME_ROCKY_MOUNTAINS, {0.035f, 75}},
	{BIOME_MOUNTAINS, {0.025f, 50}},
	{BIOME_FORESTED_MOUNTAINS, {0.02f, 40}},
	{BIOME_BADLANDS, {0.001f, 100}},
	{BIOME_JUNGLE_MOUNTAINS, {0.025f, 55}}
};

typedef enum e_entity: uint8_t
{
	ENTITY_TREE,
	ENTITY_CACTUS1,
	ENTITY_CACTUS2,
	ENTITY_PUMPKIN,
	ENTITY_BUSH,
	ENTITY_LILY_PAD
}	t_entity;

const std::map<t_entity, std::map<t_biome, float>> entities_density = {
	{
		ENTITY_TREE,
		{
			{BIOME_FOREST, 0.08f},
			{BIOME_FORESTED_MOUNTAINS, 0.07f},
			{BIOME_JUNGLE, 0.09f},
			{BIOME_JUNGLE_MOUNTAINS, 0.07f},
			{BIOME_SNOWY_TAIGA, 0.075f},
			{BIOME_SNOWY_TAIGA_MOUNTAINS, 0.065f},
			{BIOME_PLAINS, 0.002f},
			{BIOME_SAVANNA, 0.035f}
		}
	},
	{
		ENTITY_CACTUS1,
		{
			{BIOME_DESERT, 0.002f},
			{BIOME_BADLANDS, 0.0005f}
		}
	},
	{
		ENTITY_CACTUS2,
		{
			{BIOME_DESERT, 0.002f},
			{BIOME_BADLANDS, 0.0005f}
		}
	},
	{
		ENTITY_PUMPKIN,
		{
			{BIOME_FOREST, 0.01f},
			{BIOME_JUNGLE, 0.012f},
			{BIOME_SNOWY_TAIGA, 0.007f}
		}
	},
	{
		ENTITY_BUSH,
		{
			{BIOME_PLAINS, 0.01f},
			{BIOME_SAVANNA, 0.03f},
			{BIOME_FOREST, 0.015f},
			{BIOME_JUNGLE, 0.025f}
		}
	},
	{
		ENTITY_LILY_PAD,
		{
			{BIOME_OCEAN, 0.001f},
		}
	}
};

typedef struct s_biome_characteristics
{
	t_biome	biome;
	int		continental;
	int		temperature;
	int		humidity;
}	t_biome_characteristics;

t_voxel_type select_biome_voxel(t_biome biome, int y, int y_relative);
t_biome_characteristics	calculate_biome(glm::vec2 coords, glm::vec2 seed_offsets);
int interpolate_amplitude(const std::array<std::array<t_biome_characteristics, EXTENDED_SIZE>, EXTENDED_SIZE>& biomes, const glm::vec2& pos_in_chunk, glm::vec2 seed_offsets, glm::vec2 chunk_origin, bool* is_multiple_continental);

#endif
