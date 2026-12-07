/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/07 19:06:42 by qpupier          ###   ########lyon.fr   */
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

glm::vec2 get_seed_offsets(unsigned long long int seed)
{
	std::mt19937_64 rng(seed);
	std::uniform_real_distribution<float> dist(0.0f, 10000.0f);

	return (glm::vec2(dist(rng), dist(rng)));
}

Chunk::Chunk(glm::ivec2 coords) : coords(coords)
{
	int base = 150;
	float biome_frequency = 0.001f;
	unsigned long long int seed = 123456;
	glm::vec2 seed_offsets = get_seed_offsets(seed);
	std::tuple<float, int> frequencies[nb_textures] = {{0.03f, 25}, {0.01f, 10}, {0.05f, 100}, {0.001f, 50}};
	for (int z = 0; z < CHUNK_SIZE; z++)
	{
		for (int x = 0; x < CHUNK_SIZE; x++)
		{
			glm::vec2 vec2_to_perlin(coords.x * CHUNK_SIZE + x, coords.y * CHUNK_SIZE + z);

			vec2_to_perlin *= biome_frequency;
			vec2_to_perlin += seed_offsets;
			int biome = (glm::perlin(vec2_to_perlin) + 1) * 0.5f * nb_textures;
			if (biome >= nb_textures)
				biome--;
			glm::vec2 vec2(glm::vec2(coords.x * CHUNK_SIZE + x, coords.y * CHUNK_SIZE + z) * static_cast<float>(std::get<0>(frequencies[biome])));
			int perlin_y = base - (glm::perlin(vec2)) / 2 * std::get<1>(frequencies[biome]);
			for (int y = base + 3; y < perlin_y; y++)
				_blocks[x + (y * CHUNK_SIZE) + (z * CHUNK_SIZE * CHUNK_HEIGHT)] = VOXEL_WATER;
			for (int y = perlin_y; y < CHUNK_HEIGHT; y++)
				_blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = biome + 2;
		}
	}
}

void Chunk::meshing()
{
	for (int z = 0; z < CHUNK_SIZE; z++)
		for (int y = 0; y < CHUNK_HEIGHT; y++)
			for (int x = 0; x < CHUNK_SIZE; x++)
		{
			uint8_t voxel = getVoxel(x, y, z);
			if (voxel == AIR) { continue; } //air
			uint8_t mask = getVisibleFaces(x, y, z);
			if (!mask) continue;

			glm::vec3 pos(x + coords.x * CHUNK_SIZE, y, z + coords.y * CHUNK_SIZE);

			for (int f = 0; f < 6; f++)
			{
				if (!(mask & (1 << f)))
					continue;
				uint32_t base = static_cast<uint32_t>(_vertices.size());
				for (int i = 0; i < 4; i++)
				{
					Vertex v{};
					v.pos      = faceCorners[f][i] + pos;
					v.texCoord = faceUVs[i];
					v.texIndex = voxelsTextures[voxel][f];
					_vertices.push_back(v);
				}
				for (int k = 0; k < 6; k++)
					_indices.push_back(base + quadIdx[k]);
			}
		}
	const glm::vec3 min{ coords.x * CHUNK_SIZE, 0.f, coords.y * CHUNK_SIZE };
	const glm::vec3 max = min + glm::vec3{ CHUNK_SIZE, CHUNK_HEIGHT, CHUNK_SIZE };
	this->aabb = AABB(min, max);
}


static int find_unused_axe(int face)
{
	switch (face)
	{
		case 1: case 3: return 0; // X
		case 4: case 5: return 1; // Y
		case 0: case 2: return 2; // Z
		default: return -1;
	}
}

static int find_max_i(int unused_axe, const glm::ivec3& max)
{
	if (unused_axe == 0)
		return max.y;
	return max.x;
}

static int find_max_j(int unused_axe, const glm::ivec3& max)
{
	if (unused_axe == 2)
		return max.y;
	return max.z;
}

static glm::ivec3 get_min(int i, int j, int depth, int unused_axe)
{
	if (unused_axe == 0)
		return glm::ivec3(depth, i, j);
	if (unused_axe == 1)
		return glm::ivec3(i, depth, j);
	if (unused_axe == 2)
		return glm::ivec3(i, j, depth);
	throw std::runtime_error("Invalid unused axe in get_min");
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

void Chunk::greedyMeshing()
{
	for (unsigned char face = 0; face < 6; face++)
	{
		int unused_axe = find_unused_axe(face);
		int size_i = unused_axe == 0 ? CHUNK_HEIGHT : CHUNK_SIZE;
		int size_j = unused_axe == 2 ? CHUNK_HEIGHT : CHUNK_SIZE;
		for (int depth = 0; depth < (unused_axe == 1 ? CHUNK_HEIGHT : CHUNK_SIZE); depth++)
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
					bool stop = false;
					for (int m_i = i; m_i < size_i && !stop; m_i++)
					{
						int next_voxel_type;
						next_voxel_type = getGoodVoxel(m_i, j, depth, unused_axe);
						if (visited[j][m_i] || next_voxel_type != voxel_type)
							stop = true;
						if (stop)
							break;
						if (unused_axe == 0)
							max.y = m_i;
						else
							max.x = m_i;
					}
					stop = false;
					for (int m_j = j; m_j < size_j && !stop; m_j++)
					{
						for (int m_i = i; m_i <= find_max_i(unused_axe, max) && !stop; m_i++)
						{
							int next_voxel_type;
							next_voxel_type = getGoodVoxel(m_i, m_j, depth, unused_axe);
							if (visited[m_j][m_i] || next_voxel_type != voxel_type)
								stop = true;
						}
						if (stop)
							break;
						if (unused_axe == 2)
							max.y = m_j;
						else
							max.z = m_j;
					}
					max += glm::ivec3(1, 1, 1);
					glm::vec3 size = max - min;
					uint32_t base = static_cast<uint32_t>(_vertices.size());
					for (int i = 0; i < 4; i++)
					{
						Vertex v{};
						v.pos      = glm::vec3(coords.x * CHUNK_SIZE, 0, coords.y * CHUNK_SIZE) + glm::vec3(faceCorners[face][i].x ? max.x : min.x, faceCorners[face][i].y ? max.y : min.y, faceCorners[face][i].z ? max.z : min.z);
						v.texCoord = faceUVs[i];
						if (skip[face] == 0)
							v.texCoord *= glm::vec2(size.z, size.y);
						else if (skip[face] == 1)
							v.texCoord *= glm::vec2(size.x, size.z);
						else if (skip[face] == 2)
							v.texCoord *= glm::vec2(size.x, size.y);
						v.texIndex = voxelsTextures[voxel_type][face];
						_vertices.push_back(v);
					}
					for (int k = 0; k < 6; k++)
						_indices.push_back(base + quadIdx[k]);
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
