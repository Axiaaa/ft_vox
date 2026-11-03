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

Chunk::Chunk(glm::vec2 coords): coords(coords)
{
	srand(time(NULL));

	size_t count = 0;
	for (int x = 0; x < CHUNK_SIZE; x++)
	{
		std::vector<std::vector<Voxel*>>	vector_x;
		for (int y = 0; y < CHUNK_HEIGHT; y++)
		{
			std::vector<Voxel*>	vector_y;
			// int nb = random() % 3 + 1;
			int nb = CHUNK_SIZE;
			for (int z = 0; z < CHUNK_SIZE - nb; z++)
				vector_y.push_back(nullptr);
			for (int z = CHUNK_SIZE - nb; z < CHUNK_SIZE; z++)
			{
				vector_y.push_back(new Voxel({x, y, z}, (t_voxel_type)(random() % 3)));
				count++;
			}
			vector_x.push_back(vector_y);
		}
		this->voxels.push_back(vector_x);
	}
	// std::cout << "Vertices: " << count * 36 << " Blocks:" << count << std::endl;
}

Chunk::~Chunk()
{
	for (int x = 0; x < CHUNK_SIZE; x++)
		for (int y = 0; y < CHUNK_HEIGHT; y++)
			for (int z = 0; z < CHUNK_SIZE; z++)
				if (this->voxels[x][y][z])
					delete this->voxels[x][y][z];
}

unsigned char	Chunk::isVoxelVisible(int x, int y, int z, int face)
{
	switch (face)
	{
		case 0: // Front
			return (z == 0 || !this->voxels[x][y][z - 1]);
		case 1: // Right
			return (x == CHUNK_SIZE - 1 || !this->voxels[x + 1][y][z]);
		case 2: // Back
			return (z == CHUNK_SIZE - 1 || !this->voxels[x][y][z + 1]);
		case 3: // Left
			return (x == 0 || !this->voxels[x - 1][y][z]);
		case 4: // Top
			return (y == 0 || !this->voxels[x][y - 1][z]);
		case 5: // Bottom
			return (y == CHUNK_HEIGHT - 1 || !this->voxels[x][y + 1][z]);
		default:
			break;
	}
	return (1);
}

void	VulkanApp::loadVoxels()
{
	std::unordered_map<Vertex, uint32_t> uniqueVertices{};


	for (int c_y = 0; c_y < 12; c_y++)
	{
		for (int c_x = 0; c_x < 12; c_x++)
		{
			// if (c_x % 2 == c_y % 2)
			// 	continue;
			Chunk chunk({c_x, c_y});
			for (int x = 0; x < CHUNK_SIZE; x++)
				for (int y = 0; y < CHUNK_HEIGHT; y++)
					for (int z = 0; z < CHUNK_SIZE; z++)
					{
						Voxel* voxel = chunk.voxels[x][y][z];
						if (voxel)
							for (int f = 0; f < 6; f++)
								if (chunk.isVoxelVisible(x, y, z, f))
								{
									std::vector<Vertex> face = voxel->getVertices()[f];
									for (Vertex v : face)
									{
										v.pos += glm::vec3(chunk.coords.x * CHUNK_SIZE, 0, chunk.coords.y * CHUNK_SIZE);
										if (uniqueVertices.count(v) == 0)
										{
											uniqueVertices[v] = static_cast<uint32_t>(this->vertices.size());
											this->vertices.push_back(v);
										}
										this->indices.push_back(uniqueVertices[v]);
									}
								}
					}
		}
	}
}
