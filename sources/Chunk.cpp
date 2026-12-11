/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/11 13:45:45 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

# include "Chunk.hpp"
#include "Vertex.hpp"
# include "ft_vox.hpp"
#include <vulkan/vulkan_core.h>
#include <glm/gtc/noise.hpp>
#include <iostream>
#include <random>
#include <cstdint>
#include <glm/glm.hpp>
#include <map>
#include <tuple>

static glm::vec2 get_seed_offsets(unsigned long long int seed)
{
	std::mt19937_64 rng(seed);
	std::uniform_real_distribution<float> dist(0.0f, 10000.0f);

	return (glm::vec2(dist(rng), dist(rng)));
}

static t_biome select_biome(int continental, int temperature, int humidity)
{
	if (continental == 0)
	{
		if (temperature == 0)
			return BIOME_FROZEN_OCEAN;
		return BIOME_OCEAN;// Possibility to extend to different types of oceans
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

static int select_biome_voxel(t_biome biome, int y, int y_relative)
{
	switch (biome)
	{
		case BIOME_FROZEN_OCEAN: return VOXEL_ICE;
		case BIOME_OCEAN: return VOXEL_WATER;// Adapt color
		case BIOME_TUNDRA: return y_relative ? VOXEL_DIRT : VOXEL_SNOW;
		case BIOME_SNOWY_PLAINS: return y_relative ? VOXEL_DIRT : VOXEL_SNOW;
		case BIOME_SNOWY_TAIGA: return y_relative ? VOXEL_DIRT : VOXEL_GRASS_SNOW;
		case BIOME_DESERT: return VOXEL_SAND;
		case BIOME_PLAINS: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;
		case BIOME_FOREST: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;// More dark green color?
		case BIOME_SAVANNA: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;// More yellowish color?
		case BIOME_JUNGLE: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;// More flashy green color?
		case BIOME_FROZEN_PEAKS: return VOXEL_ICE;
		case BIOME_SNOWY_MOUNTAINS: return y_relative ? VOXEL_DIRT : VOXEL_SNOW;
		case BIOME_SNOWY_TAIGA_MOUNTAINS: return y_relative ? VOXEL_DIRT : VOXEL_SNOW;
		case BIOME_ROCKY_MOUNTAINS: return VOXEL_BASALT;
		case BIOME_MOUNTAINS: return y_relative ? VOXEL_DIRT : VOXEL_GRASS_SNOW;
		case BIOME_FORESTED_MOUNTAINS: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;
		case BIOME_BADLANDS: return VOXEL_DIRT;
		case BIOME_JUNGLE_MOUNTAINS: return y_relative ? VOXEL_DIRT : VOXEL_GRASS;
		default: return VOXEL_DIRT;
	}
}

static t_biome calculate_biome(glm::vec2 coords, glm::vec2 seed_offsets)
{
	int nb_levels = 3;
	int continental = (glm::perlin(coords * noises_frequencies.at("continental") + seed_offsets) + 1) * 0.5f * nb_levels;
	int temperature = (glm::perlin(coords * noises_frequencies.at("temperature") + seed_offsets) + 1) * 0.5f * nb_levels;
	int humidity = (glm::perlin(coords * noises_frequencies.at("humidity") + seed_offsets) + 1) * 0.5f * nb_levels;
	return select_biome(continental, temperature, humidity);
}

static int interpolate_amplitude(const std::array<std::array<t_biome, CHUNK_SIZE>, CHUNK_SIZE>& biomes, const glm::vec2& pos_in_chunk, glm::vec2 seed_offsets, glm::vec2 chunk_origin)
{
	int transition_depth = 10;
	t_biome biome;
	std::map<t_biome, int> other_biomes;

	if (biomes[pos_in_chunk.y][pos_in_chunk.x] == BIOME_OCEAN || biomes[pos_in_chunk.y][pos_in_chunk.x] == BIOME_FROZEN_OCEAN)
		other_biomes = {{biomes[pos_in_chunk.y][pos_in_chunk.x], 1}};
	else
		for (int j = -transition_depth; j <= transition_depth; j++)
		{
			for (int i = -transition_depth; i <= transition_depth; i++)
			{
				int distance_squared = World::distance2(glm::vec2(i, j), glm::vec2(0, 0));
				if (distance_squared > transition_depth * transition_depth)
					continue;
				if (pos_in_chunk.x + i < 0 || pos_in_chunk.x + i >= CHUNK_SIZE || pos_in_chunk.y + j < 0 || pos_in_chunk.y + j >= CHUNK_SIZE)
					biome = calculate_biome(chunk_origin + pos_in_chunk + glm::vec2(i, j), seed_offsets);
				else
					biome = biomes[pos_in_chunk.y + j][pos_in_chunk.x + i];
				if (other_biomes.find(biome) == other_biomes.end())
					other_biomes[biome] = 0;
				other_biomes[biome] += transition_depth * transition_depth - distance_squared;
			}
		}
	int total = 0;
	for (const auto& [other_biome, params] : other_biomes)
		total += params;
	float amplitude;
	float frequency;
	float height = 0;
	for (const auto& [other_biome, params] : other_biomes)
	{
		float ratio = static_cast<float>(params) / total;
		frequency = std::get<0>(biome_parameters.at(other_biome));
		amplitude = std::get<1>(biome_parameters.at(other_biome));
		height += (glm::perlin((chunk_origin + pos_in_chunk) * frequency + seed_offsets) + 1) * 0.5f * amplitude * ratio;
	}
	return (height);
}

Chunk::Chunk(glm::ivec2 coords) : coords(coords)
{
	glm::vec2 seed_offsets = get_seed_offsets(SEED);
	glm::vec2 vec2;
	std::array<std::array<t_biome, CHUNK_SIZE>, CHUNK_SIZE> biomes;
	glm::vec2 chunk_origin = glm::vec2(coords.x * CHUNK_SIZE, coords.y * CHUNK_SIZE);

	for (int z = 0; z < CHUNK_SIZE; z++)
		for (int x = 0; x < CHUNK_SIZE; x++)
			biomes[z][x] = calculate_biome(chunk_origin + glm::vec2(x, z), seed_offsets);
	int nb_levels = 3;
	for (int z = 0; z < CHUNK_SIZE; z++)
	{
		for (int x = 0; x < CHUNK_SIZE; x++)
		{
			glm::vec2 vec2_to_perlin(coords.x * CHUNK_SIZE + x, coords.y * CHUNK_SIZE + z);
			int height = interpolate_amplitude(biomes, glm::vec2(x, z), seed_offsets, chunk_origin);
			int perlin_y = BASE - height;
			for (int y = perlin_y; y < CHUNK_HEIGHT; y++)
				_blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = select_biome_voxel(biomes[z][x], y, y - BASE + height);
		}
	}
}

const uint8_t&	Chunk::getGoodVoxel(int i, int j, int depth, int unused_axe) const
{
	if (unused_axe == 0)
		return getVoxel(depth, i, j);
	if (unused_axe == 1)
		return getVoxel(i, depth, j);
	if (unused_axe == 2)
		return getVoxel(i, j, depth);
	throw std::runtime_error("Invalid unused axe in getGoodVoxel");
}

void	Chunk::testVoxels_i(int i, int j, int depth, int unused_axe, glm::ivec3& max, std::vector<std::vector<bool>>& visited, int size_i, int voxel_type, int face)
{
	for (int m_i = i; m_i < size_i; m_i++)
	{	
		auto son = get_min(m_i, j, depth, unused_axe);
		if (visited[j][m_i] || getGoodVoxel(m_i, j, depth, unused_axe) != voxel_type || !(getVisibleFaces(son.x, son.y, son.z) & (1 << face)))
			return;
		if (unused_axe == 0)
			max.y = m_i;
		else
			max.x = m_i;
	}
}

void	Chunk::testVoxels_j(int i, int j, int depth, int unused_axe, glm::ivec3& max, std::vector<std::vector<bool>>& visited, int size_j, int voxel_type, int face)
{
	for (int m_j = j; m_j < size_j; m_j++)
	{
		for (int m_i = i; m_i <= find_max_i(unused_axe, max); m_i++) {
			auto son = get_min(m_i, m_j, depth, unused_axe);
			if (visited[m_j][m_i] || getGoodVoxel(m_i, m_j, depth, unused_axe) != voxel_type || !(getVisibleFaces(son.x, son.y, son.z) & (1 << face)))
				return;
		}
		if (unused_axe == 2)
			max.y = m_j;
		else
			max.z = m_j;
	}
}

void Chunk::updateBuffers(const glm::ivec3& min, const glm::ivec3& max, const glm::ivec2& coords, int face, int voxel_type)
{
	glm::vec3 size = max - min;
	uint32_t base = static_cast<uint32_t>(_vertices.size());
	for (int i = 0; i < 4; i++)
		_vertices.push_back(calculate_vertex(coords, face, i, min, max, voxel_type, size));
	for (int k = 0; k < 6; k++)
		_indices.push_back(base + quadIdx[k]);
}

void Chunk::greedyMeshing()
{
	for (unsigned char face = 0; face < 6; face++)
	{
		int unused_axe = find_unused_axe(face);
		int size_i = unused_axe == 0 ? CHUNK_HEIGHT : CHUNK_SIZE;
		int size_j = unused_axe == 2 ? CHUNK_HEIGHT : CHUNK_SIZE;
		int size_depth = unused_axe == 1 ? CHUNK_HEIGHT : CHUNK_SIZE;
		for (int depth = 0; depth < size_depth; depth++)
		{
			std::vector<std::vector<bool>> visited(size_j, std::vector<bool>(size_i, false));
			for (int j = 0; j < size_j; j++)
			{
				for (int i = 0; i < size_i; i++)
				{
					glm::ivec3 min = get_min(i, j, depth, unused_axe);
					uint8_t mask = getVisibleFaces(min.x, min.y, min.z);
					if (!mask)
						continue;
					glm::ivec3 max(min);
					int voxel_type = getVoxel(max.x, max.y, max.z);
					if (voxel_type == AIR || visited[j][i] || !(mask & (1 << face)))
						continue;
					testVoxels_i(i, j, depth, unused_axe, max, visited, size_i, voxel_type, face);
					testVoxels_j(i, j, depth, unused_axe, max, visited, size_j, voxel_type, face);
					max += glm::ivec3(1, 1, 1);
					updateBuffers(min, max, coords, face, voxel_type);
					for (int m_j = j; m_j < find_max_j(unused_axe, max); m_j++)
						for (int m_i = i; m_i < find_max_i(unused_axe, max); m_i++)
							visited[m_j][m_i] = true;
				}
			}
		}
	}
	const glm::vec3 min{ coords.x * CHUNK_SIZE, 0.f, coords.y * CHUNK_SIZE };
	const glm::vec3 max = min + glm::vec3{ CHUNK_SIZE, CHUNK_HEIGHT, CHUNK_SIZE };
	this->aabb = AABB(min, max);
}


Chunk::~Chunk()
{}

void Chunk::releaseVkHandles()
{
	_vkChunkIndicesBufferMemory = VK_NULL_HANDLE;
	_vkChunkVertexBufferMemory = VK_NULL_HANDLE;
	_vkIndicesBuffer = VK_NULL_HANDLE;
	_vkVertexBuffer = VK_NULL_HANDLE;
}

uint8_t Chunk::getVisibleFaces(int x, int y, int z) const
{
	uint8_t mask = 0;

	if (z == 0                || !getVoxel(x, y, z - 1)) mask |= (1 << FRONT);
	if (x == CHUNK_SIZE - 1   || !getVoxel(x + 1, y, z)) mask |= (1 << RIGHT);
	if (z == CHUNK_SIZE - 1   || !getVoxel(x, y, z + 1)) mask |= (1 << BACK);
	if (x == 0                || !getVoxel(x - 1, y, z)) mask |= (1 << LEFT);
	if (y == CHUNK_HEIGHT - 1 || !getVoxel(x, y + 1, z)) mask |= (1 << TOP);
	if (y == 0                || !getVoxel(x, y - 1, z)) mask |= (1 << BOTTOM);
	return (mask);
}
