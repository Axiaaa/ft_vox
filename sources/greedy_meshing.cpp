/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   greedy_meshing.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:34:14 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/11 19:48:39 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <glm/glm.hpp>
#include "Vertex.hpp"
#include "Chunk.hpp"
#include "ft_vox.hpp"
#include "biomes.hpp"

static glm::vec2 get_face_size(int unused_axe, const glm::vec3& size)
{
	if (unused_axe == 0)
		return glm::vec2(size.z, size.y);
	if (unused_axe == 1)
		return glm::vec2(size.x, size.z);
	if (unused_axe == 2)
		return glm::vec2(size.x, size.y);
	return glm::vec2(size.x, size.y); // Should never happen, but to avoid compiler warnings
}

int find_unused_axe(int face)
{
	switch (face)
	{
		case 1: case 3: return 0;// X
		case 4: case 5: return 1;// Y
		case 0: case 2: return 2;// Z
		default: return -1;
	}
}

int find_max_i(int unused_axe, const glm::ivec3& max)
{
	if (unused_axe == 0)
		return max.y;
	return max.x;
}

int find_max_j(int unused_axe, const glm::ivec3& max)
{
	if (unused_axe == 2)
		return max.y;
	return max.z;
}

glm::ivec3 get_min(int i, int j, int depth, int unused_axe)
{
	if (unused_axe == 0)
		return glm::ivec3(depth, i, j);
	if (unused_axe == 1)
		return glm::ivec3(i, depth, j);
	if (unused_axe == 2)
		return glm::ivec3(i, j, depth);
	return glm::ivec3(i, j, depth); // Should never happen, but to avoid compiler warnings
}

Vertex calculate_vertex(const glm::ivec2& coords, t_face face, int i, const glm::ivec3& min, const glm::ivec3& max, t_voxel_type voxel_type, const glm::vec3& size)
{
	Vertex	v;

	v.pos = glm::vec3(coords.x * CHUNK_SIZE, 0, coords.y * CHUNK_SIZE);
	v.pos += faceCorners[face][i] * static_cast<glm::vec3>(max) + (1.f - faceCorners[face][i]) * static_cast<glm::vec3>(min);
	v.texCoord = faceUVs[i] * get_face_size(skip[face], size);
	v.texIndex = voxelsTextures.at(voxel_type).at(face);
	return (v);
}
