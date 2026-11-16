/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/03 18:11:41 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

# include "Chunk.hpp"
# include "Camera.hpp"
#include "Vertex.hpp"
# include "ft_vox.hpp"
#include <vulkan/vulkan_core.h>



Chunk::Chunk(glm::ivec2 coords) : coords(coords)
{
	for (int z = 0; z < CHUNK_SIZE; z++)
	for (int y = 0; y < 150; y++)
	for (int x = 0; x < CHUNK_SIZE; x++)
		_blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = 2;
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

			for (int f = 0; f < 6; f++) {
				if (!(mask & (1 << f))) continue;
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
