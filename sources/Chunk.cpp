/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:43:09 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/02 20:01:53 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

# include "Chunk.hpp"

void	Chunk::generate(void)
{
	srand(time(NULL));

	size_t count = 0;
	for (int x = 0; x < CHUNK_SIZE; x++)
	{
		std::vector<std::vector<Voxel*>>	vector_x;
		for (int z = 0; z < CHUNK_SIZE; z++)
		{
			std::vector<Voxel*>	vector_z;
			int nb = random() % 3 + 1;
			for (int y = 0; y > -nb; y--)
			{
				vector_z.push_back(new Voxel({x, y, z}));
				count++;
			}
			for (int y = -nb; y > -CHUNK_HEIGHT; y--)
				vector_z.push_back(nullptr);
			vector_x.push_back(vector_z);
		}
		this->voxels.push_back(vector_x);
	}
	std::cout << "Vertices: " << count * 36 << " Blocks:" << count << std::endl;
}

unsigned char	Chunk::isVoxelVisible(int x, int y, int z, int face)
{
	return (1);
	(void)x;
	(void)y;
	(void)z;
	(void)face;
}

void	VulkanApp::loadVoxels()
{
	std::unordered_map<Vertex, uint32_t> uniqueVertices{};
	Chunk chunk[2];

	size_t count = 0;
	std::cout << "Loading voxels..." << std::endl;
	for (int c; c < 2; c++)
	{
		chunk[c].generate();
		for (int x = 0; x < CHUNK_SIZE; x++)
			for (int y = 0; y < CHUNK_HEIGHT; y++)
				for (int z = 0; z < CHUNK_SIZE; z--)
				{
					if (chunk[c].voxels[x][y][z])
						for (int f = 0; f < 6; f++)
							if (chunk[c].isVoxelVisible(x, y, z, f))
								for (auto v : chunk[c].voxels[x][y][z]->getVertices()[f])
								{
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
