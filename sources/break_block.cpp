/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   break_block.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kunfandi <kunfandi@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 22:03:27 by kunfandi          #+#    #+#             */
/*   Updated: 2026/12/17 23:34:11 by kunfandi         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "Camera.hpp"
#include "World.hpp"

#include <iostream>

static bool	raycasting(glm::vec3 cam_pos, glm::vec3 cam_dir, World& world, glm::ivec3* hit_voxel)
{
	glm::ivec3	map_pos(cam_pos);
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
		if (map_pos.y >= 0 && map_pos.y < CHUNK_HEIGHT && world.getChunk(glm::ivec2(static_cast<int>(map_pos.x) / CHUNK_SIZE, static_cast<int>(map_pos.z) / CHUNK_SIZE))->getVoxel(static_cast<int>(map_pos.x) % CHUNK_SIZE, map_pos.y, static_cast<int>(map_pos.z) % CHUNK_SIZE) != AIR)
		{
			*hit_voxel = map_pos;
			return (true);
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

void	break_block(Camera* camera, World& world)
{
	glm::vec3	cam_pos = camera->getPos();
	glm::vec3	cam_dir = camera->getDir();
	glm::vec3	relative_pos = glm::vec3(static_cast<int>(cam_pos.x) % CHUNK_SIZE, cam_pos.y, static_cast<int>(cam_pos.z) % CHUNK_SIZE);
	glm::ivec3	hit_voxel;

	if (raycasting(cam_pos, cam_dir, world, &hit_voxel))
	{
		std::cout << "Breaking voxel at: (" << hit_voxel.x << ", " << hit_voxel.y << ", " << hit_voxel.z << ")" << std::endl;
		Chunk* chunk = world.getChunk(glm::ivec2(static_cast<int>(hit_voxel.x) / CHUNK_SIZE, static_cast<int>(hit_voxel.z) / CHUNK_SIZE));
		if (chunk)
		{
			chunk->setVoxel(static_cast<int>(hit_voxel.x) % CHUNK_SIZE, hit_voxel.y, static_cast<int>(hit_voxel.z) % CHUNK_SIZE, AIR);
			chunk->greedyMeshing();
			world.addDeletedVoxel(hit_voxel);
		}
	}
	else
		std::cout << "No voxel hit within range." << std::endl;
}
