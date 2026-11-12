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
#include "Camera.hpp"
# include "ft_vox.hpp"

Chunk::Chunk(glm::ivec2 coords): coords(coords)
{
	std::vector<std::vector<Voxel*>>	vector_x;
	std::vector<Voxel*>					vector_y;

	for (int x = 0; x < CHUNK_SIZE; x++)
	{
		for (int y = 0; y < CHUNK_HEIGHT; y++)
		{
			for (int z = 0; z < CHUNK_SIZE; z++)
				_voxels[{x, y, z}] = (new Voxel({x, y, z}, 	\
						(t_voxel_type)(random() % 3)));
		}
	}

	const glm::vec3 min{ coords.x * CHUNK_SIZE, 0.f, coords.y * CHUNK_SIZE };
	const glm::vec3 max = min + glm::vec3{ CHUNK_SIZE, CHUNK_HEIGHT, CHUNK_SIZE };
	this->aabb = AABB(min, max);

	this->createUniqueVertices();
	this->freeVoxels();
	_voxels.clear();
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

void Chunk::createUniqueVertices(void)
{
	std::unordered_map<Vertex, uint32_t>	uniqueVertices;
	Voxel*									voxel;

	for (int x = 0; x < CHUNK_SIZE; x++)
		for (int y = 0; y < CHUNK_HEIGHT; y++)
			for (int z = 0; z < CHUNK_SIZE; z++)
			{
				voxel = this->_voxels[{x, y, z}];
				if (voxel)
					for (int f = 0; f < 6; f++)
						if (this->isVoxelVisible(x, y, z, f))
							store_unique_vertices(uniqueVertices, voxel->getVertices()[f]);
			}
}


void	Chunk::store_unique_vertices(					\
		std::unordered_map<Vertex, uint32_t>& uniqueVertices, 	\
		std::vector<Vertex>& face)
{
	for (Vertex v : face)
	{
		v.pos += glm::vec3(this->coords.x * CHUNK_SIZE, 0, 	\
				this->coords.y * CHUNK_SIZE);
		if (uniqueVertices.count(v) == 0)
		{
			uniqueVertices[v] = static_cast<uint32_t>(this->_vertices.size());
			this->_vertices.push_back(v);
		}
		this->_indices.push_back(uniqueVertices[v]);
	}
}

void			Chunk::freeVoxels(void)
{
	for (int x = 0; x < CHUNK_SIZE; x++)
		for (int y = 0; y < CHUNK_HEIGHT; y++)
			for (int z = 0; z < CHUNK_SIZE; z++)
				if (this->_voxels[{x, y, z}])
					delete this->_voxels[{x, y, z}];
}

unsigned char	Chunk::isVoxelVisible(int x, int y, int z, int face)
{
	switch (face)
	{
		case FRONT:
			return (z == 0 || !this->_voxels[{x, y, z - 1}]);
		case RIGHT:
			return (x == CHUNK_SIZE - 1 || !this->_voxels[{x + 1, y, z}]);
		case BACK:
			return (z == CHUNK_SIZE - 1 || !this->_voxels[{x, y, z + 1}]);
		case LEFT:
			return (x == 0 || !this->_voxels[{x - 1, y, z}]);
		case TOP:
			return (y == 0 || !this->_voxels[{x, y - 1, z}]);
		case BOTTOM:
			return (y == CHUNK_HEIGHT - 1 || !this->_voxels[{x, y + 1, z}]);
		default:
			break;
	}
	return (1);
}
