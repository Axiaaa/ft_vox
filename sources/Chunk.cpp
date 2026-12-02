/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/02 16:18:15 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

# include "Chunk.hpp"
#include "Vertex.hpp"
# include "ft_vox.hpp"
#include <vulkan/vulkan_core.h>
# include <iostream>

Chunk::Chunk(glm::ivec2 coords) : coords(coords)
{
	srand(time(NULL));
	for (int z = 0; z < CHUNK_SIZE; z++)
	for (int y = 0; y < 256; y++)
	for (int x = 0; x < CHUNK_SIZE; x++)
	{
		if (y < 250)
			_blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = 1;
			// _blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = random() % 3 + 1;
		else
			_blocks[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_HEIGHT] = 0;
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


void Chunk::greedyMeshing()
{
	for (int z = 0; z < CHUNK_SIZE; z++)
		for (int y = 0; y < CHUNK_HEIGHT; y++)
			for (int x = 0; x < CHUNK_SIZE; x++)
			{
				uint8_t voxel = getVoxel(x, y, z);
				glm::vec3 min(z, y, z);
				glm::vec3 max;
				bool stop = false;

				if (voxel == AIR)
					continue;
				std::cout << x << " " << y << " " << z << std::endl;
				stop = false;
				for (int m_x = x; m_x < CHUNK_SIZE && !stop; m_x++)
				{
					if (getVoxel(m_x, y, z) != voxel)
						stop = true;
					max.x = m_x;
				}
				stop = false;
				for (int m_y = y; m_y < CHUNK_HEIGHT && !stop; m_y++)
				{
					for (int m_x = x; m_x < max.x && !stop; m_x++)
						if (getVoxel(m_x, m_y, z) != voxel)
							stop = true;
					max.y = m_y;
				}
				stop = false;
				for (int m_z = z; m_z < CHUNK_SIZE && !stop; m_z++)
				{
					for (int m_y = y; m_y < max.y && !stop; m_y++)
						for (int m_x = x; m_x < max.x && !stop; m_x++)
							if (getVoxel(m_x, m_y, m_z) != voxel)
								stop = true;
					max.z = m_z;
				}
				// glm::vec3 min(x, y, z);
				// glm::vec3 max(max.x, max.y, max.z);
				glm::vec3 size = max - min;
				std::cout << "size: " << size.x << " " << size.y << " " << size.z << std::endl;
				// std::cout << "min: " << min.x << " " << min.y << " " << min.z << std::endl;
				// std::cout << "max: " << max.x << " " << max.y << " " << max.z << std::endl;
				uint8_t mask = getVisibleFaces(x, y, z);
				if (!mask) continue;
				for (int m_z = z; m_z < max.z; m_z++)
					for (int m_y = y; m_y < max.y; m_y++)
						for (int m_x = x; m_x < max.x; m_x++)
							_blocks[m_x + m_y * CHUNK_SIZE + m_z * CHUNK_SIZE * CHUNK_HEIGHT] = AIR;
				for (int f = 0; f < 6; f++)
				{
					if (!(mask & (1 << f)))
						continue;
					uint32_t base = static_cast<uint32_t>(_vertices.size());
					for (int i = 0; i < 4; i++)
					{
						Vertex v{};
						v.pos      = glm::vec3(coords.x * CHUNK_SIZE, 0, coords.y * CHUNK_SIZE) + glm::vec3(faceCorners[f][i].x ? max.x : min.x, faceCorners[f][i].y ? max.y : min.y, faceCorners[f][i].z ? max.z : min.z);
						v.texCoord = faceUVs[i];
						if (skip[f] == 0)
							v.texCoord *= glm::vec2(size.y, size.z);
						else if (skip[f] == 1)
							v.texCoord *= glm::vec2(size.x, size.z);
						else if (skip[f] == 2)
							v.texCoord *= glm::vec2(size.x, size.y);
						v.texIndex = voxelsTextures[voxel][f];
						_vertices.push_back(v);
					}
					for (int k = 0; k < 6; k++)
						_indices.push_back(base + quadIdx[k]);
				}
			}
	// const int size[3] = { CHUNK_SIZE, CHUNK_HEIGHT, CHUNK_SIZE };
	// auto axesFor = [](int face, int& d, int& u, int& v) {
	//     switch (face) {
	//         case TOP: case BOTTOM: d = 1; u = 0; v = 2; break; // slice in XZ
	//         case LEFT: case RIGHT: d = 0; u = 2; v = 1; break; // slice in ZY
	//         default:               d = 2; u = 0; v = 1; break; // FRONT/BACK: XY
	//     }
	// };

	// std::vector<uint8_t> mask;

	// for (int face = 0; face < 6; face++)
	// {
	//     int d, u, v;
	//     axesFor(face, d, u, v);
	//     const int U = size[u], V = size[v], D = size[d];
	//     mask.assign(U * V, AIR);

	//     for (int s = 0; s < D; s++)
	//     {
	//         bool active = false;
	//         std::fill(mask.begin(), mask.end(), AIR);
	//         for (int j = 0; j < V; j++)
	//             for (int i = 0; i < U; i++)
	//             {
	//                 int p[3];
	//                 p[d] = s; p[u] = i; p[v] = j;
	//                 uint8_t voxel = getVoxel(p[0], p[1], p[2]);
	//                 if (voxel == AIR) continue;
	//                 if (!(getVisibleFaces(p[0], p[1], p[2]) & (1 << face))) continue;
	//                 mask[i + j * U] = voxel;
	//                 active = true;
	//             }
	//         if (!active) continue;

	//         for (int j = 0; j < V; j++)
	//             for (int i = 0; i < U; i++)
	//             {
	//                 uint8_t type = mask[i + j * U];
	//                 if (type == AIR) continue;

	//                 int w = 1, h = 1;
	//                 while (i + w < U && mask[(i + w) + j * U] == type) w++;
	//                 while (j + h < V)
	//                 {
	//                     bool ok = true;
	//                     for (int k = 0; k < w; k++)
	//                         if (mask[(i + k) + (j + h) * U] != type) { ok = false; break; }
	//                     if (!ok) break;
	//                     h++;
	//                 }
	//                 for (int b = 0; b < h; b++)
	//                     for (int a = 0; a < w; a++)
	//                         mask[(i + a) + (j + b) * U] = AIR;

	//                 float origin[3];
	//                 origin[d] = (float)s; origin[u] = (float)i; origin[v] = (float)j;
	//                 origin[0] += coords.x * CHUNK_SIZE;
	//                 origin[2] += coords.y * CHUNK_SIZE;

	//                 uint32_t base = (uint32_t)_vertices.size();
	//                 for (int c = 0; c < 4; c++)
	//                 {
	//                     glm::vec3 corner = faceCorners[face][c];
	//                     float cc[3] = { corner.x, corner.y, corner.z };

	//                     float uvU = cc[u];
	//                     float uvV = cc[v];
	//                     cc[u] *= w;
	//                     cc[v] *= h;

	//                     Vertex vert{};
	//                     vert.pos = glm::vec3(cc[0] + origin[0], cc[1] + origin[1], cc[2] + origin[2]);
	//                     vert.texCoord = glm::vec2(uvU * w, uvV * h);
	//                     vert.texIndex = voxelsTextures[type][face];
	//                     _vertices.push_back(vert);
	//                 }
	//                 for (int k = 0; k < 6; k++)
	//                     _indices.push_back(base + quadIdx[k]);
	//             }
	//     }
	// }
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
