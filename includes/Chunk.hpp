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

# include "Vertex.hpp"
# include "Voxel.hpp"
# include "glm/fwd.hpp"
# include <cstdint>
#include <unordered_map>
# include <vector>

# define CHUNK_SIZE 32
# define CHUNK_HEIGHT 100

constexpr int CHUNK_X = 16;
constexpr int CHUNK_Y = 256;
constexpr int CHUNK_Z = 16;


class ChunkMesh {


	protected:

		std::vector<uint32_t>								_indices;
		std::vector<Vertex>									_vertices;
		std::unordered_map<glm::ivec3, Voxel*>				_voxels;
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

		glm::ivec2		coords;

		inline int idx(int x, int y, int z) { return x + z * CHUNK_X + y * CHUNK_X * CHUNK_Z; }

		VkBuffer&			getVkIndicesBuffer() { return _vkIndicesBuffer; }
		VkBuffer&			getVkVertexBuffer() { return _vkVertexBuffer; }
		VkDeviceMemory&		getVkChunkVertexBufferMemory() { return _vkChunkVertexBufferMemory; }
		VkDeviceMemory&		getVkChunkIndicesBufferMemory() { return _vkChunkIndicesBufferMemory; }

		const std::vector<Vertex>&			getVertices() const { return _vertices; }
		const std::vector<uint32_t>&		getIndices()  const { return _indices; }

		void			createUniqueVertices(void); //Populate the chunk with voxels
		unsigned char	isVoxelVisible(int x, int y, int z, int face);
		void			freeVoxels(void);
		void 			releaseVkHandles();
		void			store_unique_vertices(std::unordered_map<Vertex, uint32_t>& uniqueVertices, std::vector<Vertex>& face);
		// std::vector<std::vector<std::vector<Voxel*>>> voxels;
};

#endif
