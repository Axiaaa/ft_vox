/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:34:11 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/03 18:10:07 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHUNK_HPP
# define CHUNK_HPP

# include "Camera.hpp"
# include "Vertex.hpp"
# include "glm/fwd.hpp"
# include <cstdint>
# include <vector>

# define CHUNK_SIZE 32
# define CHUNK_HEIGHT 256

class ChunkMesh {


	protected:

		std::vector<uint32_t>								_indices;
		std::vector<Vertex>									_vertices;
		VkBuffer 											_vkVertexBuffer = VK_NULL_HANDLE;
		VkBuffer 											_vkIndicesBuffer = VK_NULL_HANDLE;
		VkDeviceMemory										_vkChunkVertexBufferMemory = VK_NULL_HANDLE;
		VkDeviceMemory										_vkChunkIndicesBufferMemory = VK_NULL_HANDLE;
		
};

class Chunk: ChunkMesh
{
	public:
		Chunk(glm::ivec2 coords);
		~Chunk();

		std::array<uint8_t, CHUNK_SIZE*256*CHUNK_SIZE> _blocks{};
		// AABB											aabb;
		glm::ivec2										coords;

		void meshing();
		void greedyMeshing();
		VkBuffer&			getVkIndicesBuffer() { return _vkIndicesBuffer; }
		VkBuffer&			getVkVertexBuffer() { return _vkVertexBuffer; }
		VkDeviceMemory&		getVkChunkVertexBufferMemory() { return _vkChunkVertexBufferMemory; }
		VkDeviceMemory&		getVkChunkIndicesBufferMemory() { return _vkChunkIndicesBufferMemory; }

		const std::vector<Vertex>&			getVertices() const { return _vertices; }
		const std::vector<uint32_t>&		getIndices()  const { return _indices; }

		uint8_t 				getVisibleFaces(int x, int y, int z) const;
		void 					releaseVkHandles();
		// std::vector<std::vector<std::vector<Voxel*>>> voxels;

		bool isBufferCreated = false;

		const uint8_t& getVoxel(int x, int y, int z) const
		{
			return _blocks[x + (y * CHUNK_SIZE) + (z * CHUNK_SIZE * CHUNK_HEIGHT)];
		}

};

#endif
