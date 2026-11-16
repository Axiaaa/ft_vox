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

#include "Camera.hpp"
# include "Vertex.hpp"
# include "Voxel.hpp"
# include "glm/fwd.hpp"
# include <cstdint>
#include <unordered_map>
# include <vector>

# define CHUNK_SIZE 32
# define CHUNK_HEIGHT 100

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

		std::array<uint8_t, CHUNK_SIZE*256*CHUNK_SIZE> _blocks;
		AABB			aabb;
		glm::ivec2		coords;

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

		const uint8_t& getVoxel(u_int8_t x, u_int8_t y, u_int8_t z) const 
		{ 
			return _blocks[x + (y * CHUNK_SIZE) + (z * CHUNK_SIZE * CHUNK_HEIGHT)]; 
		}

		const uint8_t& getVoxel(u_int8_t x, u_int8_t y, u_int8_t z) 
		{ 
			return _blocks[x + (y * CHUNK_SIZE) + (z * CHUNK_SIZE * CHUNK_HEIGHT)]; 
		}

};

#endif
