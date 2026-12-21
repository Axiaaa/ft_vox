/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   break_block.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 22:03:27 by kunfandi          #+#    #+#             */
/*   Updated: 2026/12/21 19:16:25 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "Camera.hpp"
#include "World.hpp"
#include "VulkanApp.hpp"

static int floorDiv(int a, int b)
{
	int q = a / b;
	if ((a % b != 0) && ((a < 0) != (b < 0)))
		--q;
	return q;
}

static int posMod(int a, int b)
{
	return ((a % b) + b) % b;
}

static bool	raycasting(glm::vec3 cam_pos, glm::vec3 cam_dir, World& world, glm::ivec3* hit_voxel)
{
	glm::vec3	map_pos(floor(cam_pos.x), floor(cam_pos.y), floor(cam_pos.z));
	glm::ivec3	step;
	glm::vec3	max;
	glm::vec3	delta;
	float		distance(0);

	for (int i = 0; i < 3; i++)
	{
		if (cam_dir[i] > 0.0f)
		{
			step[i] = 1;
			max[i] = (map_pos[i] + 1.0f - cam_pos[i]) / cam_dir[i];
			delta[i] = 1.0f / cam_dir[i];
		}
		else if (cam_dir[i] < 0.0f)
		{
			step[i] = -1;
			max[i] = (map_pos[i] - cam_pos[i]) / cam_dir[i];
			delta[i] = -1.0f / cam_dir[i];
		}
		else
		{
			step[i] = 0;
			max[i] = INFINITY;
			delta[i] = INFINITY;
		}
	}
	while (distance <= BREAK_DISTANCE)
	{

		if (map_pos.y >= 0 && map_pos.y < CHUNK_HEIGHT)
		{
			int wx = static_cast<int>(map_pos.x);
			int wz = static_cast<int>(map_pos.z);
			glm::ivec2 chunkCoord(floorDiv(wx, CHUNK_SIZE), floorDiv(wz, CHUNK_SIZE));
			Chunk* c = world.getChunk(chunkCoord);
			if (!c)
				return (false);
			t_voxel_type voxel = c->getVoxel(posMod(wx, CHUNK_SIZE), static_cast<int>(map_pos.y), posMod(wz, CHUNK_SIZE));

			if (voxel != AIR && voxel != VOXEL_WATER && voxel != VOXEL_LILY_PAD)
			{
				*hit_voxel = glm::ivec3(wx, static_cast<int>(map_pos.y), wz);
				return (true);
			}
		}
		if (max.x < max.y && max.x < max.z)
		{
			map_pos.x += step.x;
			distance = max.x;
			max.x += delta.x;
		}
		else if (max.y < max.z)
		{
			map_pos.y += step.y;
			distance = max.y;
			max.y += delta.y;
		}
		else
		{
			map_pos.z += step.z;
			distance = max.z;
			max.z += delta.z;
		}
	}
	return (false);
}



static void rebuildChunk(const glm::ivec2& coords,World& world, const glm::ivec3& voxel, VulkanApp* vkApp)
{
    Chunk* current = world.getChunk(coords);
    if (!current)
        return;

    const int localX = voxel.x - coords.x * CHUNK_SIZE;
    const int localZ = voxel.z - coords.y * CHUNK_SIZE;

    current->setVoxel(localX, voxel.y, localZ, AIR);

    Chunk* updated = new Chunk(*current);
    updated->greedyMeshing();
	world.addChunk(updated);
	vkApp->vkCreateChunkBuffers(updated);
}

void break_block(Camera* camera, World& world, VulkanApp* vkApp)
{
	glm::vec3  cam_pos = camera->getPos();
	glm::vec3  cam_dir = camera->getDir();
	glm::ivec3 hit_voxel;

	if (!raycasting(cam_pos, cam_dir, world, &hit_voxel))
		return;
	glm::ivec2 chunkCoord(floorDiv(hit_voxel.x, CHUNK_SIZE),
						  floorDiv(hit_voxel.z, CHUNK_SIZE));
	Chunk* current = world.getChunk(chunkCoord);
	if (!current)
		return;

	Chunk* updated = new Chunk(*current);
	updated->setVoxel(posMod(hit_voxel.x, CHUNK_SIZE),
					hit_voxel.y,
					posMod(hit_voxel.z, CHUNK_SIZE),
					AIR);

	world.addDeletedVoxel(hit_voxel);
	rebuildChunk(chunkCoord, world, hit_voxel, vkApp);

	int lx = posMod(hit_voxel.x, CHUNK_SIZE);
	int lz = posMod(hit_voxel.z, CHUNK_SIZE);
	if (lx == 0)				rebuildChunk(chunkCoord + glm::ivec2(-1, 0), world, hit_voxel, vkApp);
	if (lx == CHUNK_SIZE - 1) 	rebuildChunk(chunkCoord + glm::ivec2( 1, 0), world, hit_voxel, vkApp);
	if (lz == 0)				rebuildChunk(chunkCoord + glm::ivec2(0, -1), world, hit_voxel, vkApp);
	if (lz == CHUNK_SIZE - 1) rebuildChunk(chunkCoord + glm::ivec2(0,  1), world, hit_voxel, vkApp);
}