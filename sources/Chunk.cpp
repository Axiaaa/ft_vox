/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/21 19:15:06 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <vulkan/vulkan_core.h>
#include <glm/gtc/noise.hpp>

#include "Noise.hpp"
#include "Chunk.hpp"
#include "Vertex.hpp"
#include "ft_vox.hpp"
#include "biomes.hpp"

extern unsigned long long int seed;
extern Noise noiseMaker;

Chunk::Chunk(const Chunk& other)
    : ChunkMesh(),
      _blocks(other._blocks),
      aabb(other.aabb),
      coords(other.coords)
{}

static int	deterministic_hash(unsigned int x, unsigned int z, unsigned int seed)
{
	unsigned int h = seed;
	h ^= x * 374761393u;
	h ^= z * 668265263u;
	h = (h ^ (h >> 13)) * 1274126177u;
	return (h ^ (h >> 16));
}

bool isVoxelDeleted(const std::vector<glm::ivec3>& deletedBlockEntries, const glm::ivec3& voxel)
{
	for (const auto& deletedVoxel : deletedBlockEntries)
		if (deletedVoxel == voxel)
			return true;
	return false;
}

void	Chunk::set_entities(glm::vec2 world_coords, glm::vec2 seed_offsets_vec2, t_biome_characteristics biome, int perlin_y, int x, int z, std::vector<glm::ivec3> deletedBlockEntries, glm::ivec3 chunk_origin)
{
	int offset = 0;
	for (auto [entity, density_map] : entities_density)
	{
		unsigned int hash = deterministic_hash(world_coords.x + seed_offsets_vec2.x, world_coords.y + seed_offsets_vec2.y, seed + offset);
		if (density_map.find(biome.biome) == density_map.end())
			continue;
		float entity_probability = density_map.at(biome.biome);
		long long int size = 1 / entity_probability;
		unsigned long long int usize = size;
		if (size < 0)
			usize = SIZE_MAX;
		if (hash % usize < 1)
		{
			if (entity == ENTITY_TREE && perlin_y >= 3 && !getVoxel(x, perlin_y - 3, z) && !getVoxel(x, perlin_y - 2, z) && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 3, z)))
					setVoxel(x, perlin_y - 3, z, VOXEL_LEAVES);
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 2, z)))
					setVoxel(x, perlin_y - 2, z, VOXEL_TREE);
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 1, z)))
					setVoxel(x, perlin_y - 1, z, VOXEL_TREE);
			}
			else if (entity == ENTITY_CACTUS1 && perlin_y >= 2 && !getVoxel(x, perlin_y - 2, z) && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 1, z)))
					setVoxel(x, perlin_y - 1, z, VOXEL_CACTUS_TOP);
			}
			else if (entity == ENTITY_CACTUS2 && perlin_y >= 2 && !getVoxel(x, perlin_y - 2, z) && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 2, z)))
					setVoxel(x, perlin_y - 2, z, VOXEL_CACTUS_TOP);
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 1, z)))
					setVoxel(x, perlin_y - 1, z, VOXEL_CACTUS_BOTTOM);
			}
			else if (entity == ENTITY_PUMPKIN && perlin_y >= 1 && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 1, z)))
					setVoxel(x, perlin_y - 1, z, VOXEL_PUMPKIN);
			}
			else if (entity == ENTITY_BUSH && perlin_y >= 1 && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y - 1, z)))
					setVoxel(x, perlin_y - 1, z, VOXEL_AZALEA);
			}
			else if (entity == ENTITY_LILY_PAD && perlin_y >= 1 && !getVoxel(x, perlin_y - 1, z))
			{
				if (!isVoxelDeleted(deletedBlockEntries, chunk_origin + glm::ivec3(x, perlin_y, z)))
					setVoxel(x, perlin_y, z, VOXEL_LILY_PAD);
			}
		}
		offset++;
	}
}



Chunk::Chunk(glm::ivec2 coords, int extended_size, glm::vec2 seed_offsets_vec2, std::vector<glm::ivec3> deletedBlockEntries) : coords(coords)
{
	
	glm::vec2 chunk_origin = glm::vec2(coords.x * CHUNK_SIZE, coords.y * CHUNK_SIZE);
	glm::ivec3 chunk_origin_3d = glm::ivec3(chunk_origin.x, 0, chunk_origin.y);
	std::array<std::array<t_biome_characteristics, EXTENDED_SIZE>, EXTENDED_SIZE> biomes;

	for (int z = -TRANSITION_DISTANCE - 1; z <= extended_size; z++)
		for (int x = -TRANSITION_DISTANCE - 1; x <= extended_size; x++)
			biomes[z + TRANSITION_DISTANCE + 1][x + TRANSITION_DISTANCE + 1] = calculate_biome(chunk_origin + glm::vec2(x, z), seed_offsets_vec2);
	for (int z = -1; z <= CHUNK_SIZE; z++)
	{
		for (int x = -1; x <= CHUNK_SIZE; x++)
		{
			bool is_multiple_continental = false;
			int height = interpolate_amplitude(biomes, glm::vec2(x, z), seed_offsets_vec2, chunk_origin, &is_multiple_continental);
			glm::vec2 world_coords = chunk_origin + glm::vec2(x, z);
			t_biome_characteristics biome = biomes[z + TRANSITION_DISTANCE + 1][x + TRANSITION_DISTANCE + 1];
			int perlin_y = std::max(0, BASE - height);
			for (int y = perlin_y; y < CHUNK_HEIGHT; y++)
			{
				int y_relative = std::max(0, y - BASE + height);
			t_biome_characteristics biome = biomes[z + TRANSITION_DISTANCE + 1][x + TRANSITION_DISTANCE + 1];
				glm::vec3 p = glm::vec3(chunk_origin.x + x, y, chunk_origin.y + z) * 0.02f;

				float cave_noise1 = std::abs(noiseMaker.Simplex3D(p));
				float cave_noise2 = std::abs(noiseMaker.Simplex3D(p + glm::vec3(31.4f, 47.2f, 12.7f)));
				float threshold;
				if (y < BASE + 20)
					threshold = 0.12f;
				else if (y < BASE + 100)	
					threshold = 0.2f;
				else
					threshold = 0.25f;
				if (y > BASE - 10 && biome.continental && cave_noise1 < threshold && cave_noise2 < threshold && y < CHUNK_HEIGHT - 1 || isVoxelDeleted(deletedBlockEntries, chunk_origin_3d + glm::ivec3(x, y, z)))
					setVoxel(x, y, z, AIR);
				else
					setVoxel(x, y, z, select_biome_voxel(biome.biome, y, y_relative));
			}
			if (biome.continental == 2 && !is_multiple_continental && perlin_y > BASE - 10)
				for (int y = BASE - 10; y < perlin_y; y++)
					setVoxel(x, y, z, biome.temperature == 0 ? VOXEL_ICE : VOXEL_WATER);
			else if (getVoxel(x, perlin_y, z) != AIR)
				set_entities(world_coords, seed_offsets_vec2, biome, perlin_y, x, z, deletedBlockEntries, chunk_origin_3d);
		}
	}
}

const t_voxel_type&	Chunk::getGoodVoxel(int i, int j, int depth, int unused_axe) const
{
	if (unused_axe == 0)
		return getVoxel(depth, i, j);
	if (unused_axe == 1)
		return getVoxel(i, depth, j);
	if (unused_axe == 2)
		return getVoxel(i, j, depth);
	return getVoxel(i, j, depth);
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

void Chunk::updateBuffers(const glm::ivec3& min, const glm::ivec3& max, const glm::ivec2& coords, t_face face, t_voxel_type voxel_type)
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
					t_voxel_type voxel_type = getVoxel(max.x, max.y, max.z);
					if (voxel_type == AIR || visited[j][i] || !(mask & (1 << face)))
						continue;
					testVoxels_i(i, j, depth, unused_axe, max, visited, size_i, voxel_type, face);
					testVoxels_j(i, j, depth, unused_axe, max, visited, size_j, voxel_type, face);
					max += glm::ivec3(1, 1, 1);
					updateBuffers(min, max, coords, static_cast<t_face>(face), voxel_type);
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

const uint8_t Chunk::getVisibleFaces(int x, int y, int z) const
{
    uint8_t mask = 0;

    if (!getVoxel(x,     y, z - 1)) mask |= (1 << FRONT);
    if (!getVoxel(x + 1, y, z    )) mask |= (1 << RIGHT);
    if (!getVoxel(x,     y, z + 1)) mask |= (1 << BACK);
    if (!getVoxel(x - 1, y, z    )) mask |= (1 << LEFT);

    if (y == CHUNK_HEIGHT - 1 || !getVoxel(x, y + 1, z)) mask |= (1 << BOTTOM);
    if (y == 0                || !getVoxel(x, y - 1, z)) mask |= (1 << TOP);

    return (mask);
}
