/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   biomes.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:32:35 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/15 17:00:00 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>

#include "biomes.hpp"
#include "Chunk.hpp"
#include "ft_vox.hpp"

static t_biome select_biome(int continental, int temperature, int humidity)
{
	if (continental == 0)
	{
		if (temperature == 0)
			return BIOME_FROZEN_OCEAN;
		return BIOME_OCEAN;
	}
	if (continental == 1)
	{
		if (temperature == 0)
		{
			if (humidity == 0)
				return BIOME_TUNDRA;
			if (humidity == 1)
				return BIOME_SNOWY_PLAINS;
			return BIOME_SNOWY_TAIGA;
		}
		if (temperature == 1)
		{
			if (humidity == 0)
				return BIOME_DESERT;
			if (humidity == 1)
				return BIOME_PLAINS;
			return BIOME_FOREST;
		}
		if (humidity == 0)
			return BIOME_DESERT;
		if (humidity == 1)
			return BIOME_SAVANNA;
		return BIOME_JUNGLE;
	}
	if (temperature == 0)
	{
		if (humidity == 0)
			return BIOME_FROZEN_PEAKS;
		if (humidity == 1)
			return BIOME_SNOWY_MOUNTAINS;
		return BIOME_SNOWY_TAIGA_MOUNTAINS;
	}
	if (temperature == 1)
	{
		if (humidity == 0)
			return BIOME_ROCKY_MOUNTAINS;
		if (humidity == 1)
			return BIOME_MOUNTAINS;
		return BIOME_FORESTED_MOUNTAINS;
	}
	if (humidity == 0)
		return BIOME_BADLANDS; 	
	if (humidity == 1)
		return BIOME_ROCKY_MOUNTAINS;
	return BIOME_JUNGLE_MOUNTAINS;
}

static void	add_biomes_distribution(const std::array<std::array<t_biome, EXTENDED_SIZE>, EXTENDED_SIZE>& biomes, std::map<t_biome, int>& other_biomes, const glm::vec2& pos_in_chunk, glm::vec2 seed_offsets, glm::vec2 chunk_origin, int transition_depth, int i, int j)
{
	int		distance_squared;
	t_biome	biome;

	distance_squared = World::distance2(glm::vec2(i, j), glm::vec2(0, 0));
	if (distance_squared > transition_depth * transition_depth)
		return;
	biome = biomes[pos_in_chunk.y + TRANSITION_DISTANCE + 1 + j][pos_in_chunk.x + TRANSITION_DISTANCE + 1 + i];
	if (other_biomes.find(biome) == other_biomes.end())
		other_biomes[biome] = 0;
	if (biome == BIOME_OCEAN || biome == BIOME_FROZEN_OCEAN || biome == BIOME_DESERT)
		other_biomes[biome] += transition_depth * transition_depth * 2;
	else
		other_biomes[biome] += transition_depth * transition_depth - distance_squared;
}

static int	interpolate_y(std::map<t_biome, int> other_biomes, glm::vec2 pos, glm::vec2 seed_offsets)
{
	int		total;
	float	amplitude;
	float	frequency;
	float	height;
	float	ratio;

	total = 0;
	for (const auto& [other_biome, params] : other_biomes)
		total += params;
	height = 0;
	for (const auto& [other_biome, params] : other_biomes)
	{
		ratio = static_cast<float>(params) / total;
		frequency = std::get<0>(biome_parameters.at(other_biome));
		amplitude = std::get<1>(biome_parameters.at(other_biome));
		height += (glm::perlin(pos * frequency + seed_offsets) + 1) * 0.5f * amplitude * ratio;
	}
	return (height);
}

t_voxel_type select_biome_voxel(t_biome biome, int y, int y_relative)
{
	int badlands_top = BASE - std::get<1>(biome_parameters.at(BIOME_BADLANDS));

	switch (biome)
	{
		case BIOME_FROZEN_OCEAN: return VOXEL_ICE;
		case BIOME_OCEAN: return VOXEL_WATER;// Adapt color
		case BIOME_TUNDRA: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_SNOWY_PLAINS: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_SNOWY_TAIGA: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_DESERT: return y_relative ? VOXEL_SAND_STONE : VOXEL_SAND;
		case BIOME_PLAINS: return y_relative == 0 ? VOXEL_GRASS : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_FOREST: return y_relative == 0 ? VOXEL_PODZOL : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_SAVANNA: return y_relative == 0 ? VOXEL_GRASS : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;// More yellowish color?
		case BIOME_JUNGLE: return y_relative == 0 ? VOXEL_PODZOL : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_FROZEN_PEAKS: return y_relative ? VOXEL_ICE : VOXEL_SNOW;
		case BIOME_SNOWY_MOUNTAINS: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_SNOWY_TAIGA_MOUNTAINS: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_ROCKY_MOUNTAINS: return y < 50 ? VOXEL_STONE_SNOW : VOXEL_STONE;
		case BIOME_MOUNTAINS: return y_relative == 0 ? VOXEL_DIRT_SNOW : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_FORESTED_MOUNTAINS: return y_relative == 0 ? VOXEL_GRASS : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		case BIOME_BADLANDS: return y < badlands_top + 30 ? VOXEL_RED_SAND : y < badlands_top + 35 ? VOXEL_TERRACOTTA : y < badlands_top + 42 ? VOXEL_TERRACOTTA_ORANGE : y < badlands_top + 50 ? VOXEL_TERRACOTTA_RED : y < badlands_top + 53 ? VOXEL_TERRACOTTA_YELLOW : y < badlands_top + 54 ? VOXEL_TERRACOTTA_WHITE : y < badlands_top + 55 ? VOXEL_TERRACOTTA_BROWN : VOXEL_TERRACOTTA;
		case BIOME_JUNGLE_MOUNTAINS: return y_relative == 0 ? VOXEL_GRASS : y_relative < 5 ? VOXEL_DIRT : VOXEL_STONE;
		default: return VOXEL_DIRT;
	}
}

t_biome calculate_biome(glm::vec2 coords, glm::vec2 seed_offsets)
{
	int nb_levels = 3;
	int continental = (glm::perlin(coords * noises_frequencies.at(NOISE_CONTINENTAL) + seed_offsets) + 1) * 0.5f * nb_levels;
	int temperature = (glm::perlin(coords * noises_frequencies.at(NOISE_TEMPERATURE) + seed_offsets) + 1) * 0.5f * nb_levels;
	int humidity = (glm::perlin(coords * noises_frequencies.at(NOISE_HUMIDITY) + seed_offsets) + 1) * 0.5f * nb_levels;
	return select_biome(continental, temperature, humidity);
}

int interpolate_amplitude(const std::array<std::array<t_biome, EXTENDED_SIZE>, EXTENDED_SIZE>& biomes, const glm::vec2& pos_in_chunk, glm::vec2 seed_offsets, glm::vec2 chunk_origin)
{
	std::map<t_biome, int> other_biomes;

	if (biomes[pos_in_chunk.y + TRANSITION_DISTANCE + 1][pos_in_chunk.x + TRANSITION_DISTANCE + 1] == BIOME_OCEAN || biomes[pos_in_chunk.y + TRANSITION_DISTANCE + 1][pos_in_chunk.x + TRANSITION_DISTANCE + 1] == BIOME_FROZEN_OCEAN || biomes[pos_in_chunk.y + TRANSITION_DISTANCE + 1][pos_in_chunk.x + TRANSITION_DISTANCE + 1] == BIOME_DESERT)
		other_biomes = {{biomes[pos_in_chunk.y + TRANSITION_DISTANCE + 1][pos_in_chunk.x + TRANSITION_DISTANCE + 1], 1}};
	else
		for (int j = -TRANSITION_DISTANCE; j <= TRANSITION_DISTANCE; j++)
			for (int i = -TRANSITION_DISTANCE; i <= TRANSITION_DISTANCE; i++)
				add_biomes_distribution(biomes, other_biomes, pos_in_chunk, seed_offsets, chunk_origin, TRANSITION_DISTANCE, i, j);
	return (interpolate_y(other_biomes, chunk_origin + pos_in_chunk, seed_offsets));
}
