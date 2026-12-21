/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:34:11 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/21 18:21:52 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHUNK_HPP
# define CHUNK_HPP

# include "AABB.hpp"
# include "Vertex.hpp"
# include "glm/fwd.hpp"

# include "biomes.hpp"
# define PADDED_SIZE  (CHUNK_SIZE + 2)

class World;

class ChunkMesh {


	protected:

		std::vector<uint32_t>	_indices;
		std::vector<Vertex>		_vertices;
		VkBuffer				_vkVertexBuffer = VK_NULL_HANDLE;
		VkBuffer 				_vkIndicesBuffer = VK_NULL_HANDLE;
		VkDeviceMemory			_vkChunkVertexBufferMemory = VK_NULL_HANDLE;
		VkDeviceMemory			_vkChunkIndicesBufferMemory = VK_NULL_HANDLE;
		
};

class Chunk: ChunkMesh
{
	public:
		Chunk(glm::ivec2 coords, int extended_size, glm::vec2 seed_offsets_vec2, const std::vector<glm::ivec3> deletedBlockEntries);
		~Chunk();
		Chunk(const Chunk& other);
		std::array<t_voxel_type, PADDED_SIZE * CHUNK_HEIGHT * PADDED_SIZE> _blocks{};
		AABB											aabb;
		glm::ivec2										coords;

		void 								greedyMeshing();
		VkBuffer&							getVkIndicesBuffer() { return _vkIndicesBuffer; }
		VkBuffer&							getVkVertexBuffer() { return _vkVertexBuffer; }
		VkDeviceMemory&						getVkChunkVertexBufferMemory() { return _vkChunkVertexBufferMemory; }
		VkDeviceMemory&						getVkChunkIndicesBufferMemory() { return _vkChunkIndicesBufferMemory; }

		const std::vector<Vertex>&			getVertices() const { return _vertices; }
		const std::vector<uint32_t>&		getIndices()  const { return _indices; }

		const uint8_t						getVisibleFaces(int x, int y, int z) const;
		void 								releaseVkHandles();

		bool isBufferCreated = false;

		static size_t index(int x, int y, int z)
		{
			return (x + 1 + y * PADDED_SIZE + (z + 1) * PADDED_SIZE * CHUNK_HEIGHT);
		}


		const t_voxel_type&	getGoodVoxel(int i, int j, int depth, int unused_axe) const;
		const t_voxel_type&	getVoxel(int x, int y, int z) const { return _blocks[index(x, y, z)]; }
		void				setVoxel(int x, int y, int z, t_voxel_type type) { _blocks[index(x, y, z)] = type; }

		void	testVoxels_i(int i, int j, int depth, int unused_axe, glm::ivec3& max, std::vector<std::vector<bool>>& visited, int size_i, int voxel_type, int face);
		void	testVoxels_j(int i, int j, int depth, int unused_axe, glm::ivec3& max, std::vector<std::vector<bool>>& visited, int size_j, int voxel_type, int face);
		void	updateBuffers(const glm::ivec3& min, const glm::ivec3& max, const glm::ivec2& coords, t_face face, t_voxel_type voxel_type);
		void	set_entities(glm::vec2 world_coords, glm::vec2 seed_offsets_vec2, t_biome_characteristics biome, int perlin_y, int x, int z, std::vector<glm::ivec3> deletedBlockEntries, glm::ivec3 chunk_origin_3d);
};

int find_unused_axe(int face);
int find_max_i(int unused_axe, const glm::ivec3& max);
int find_max_j(int unused_axe, const glm::ivec3& max);
glm::ivec3 get_min(int i, int j, int depth, int unused_axe);

Vertex calculate_vertex(const glm::ivec2& coords, t_face face, int i, const glm::ivec3& min, const glm::ivec3& max, t_voxel_type voxel_type, const glm::vec3& size);

#endif
