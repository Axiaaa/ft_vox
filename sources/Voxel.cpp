/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Voxel.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamerly <lcamerly@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 14:35:18 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/25 08:04:29 by lcamerly         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Voxel.hpp"

// Constructor
Voxel::Voxel(glm::vec3 pos) : pos(pos)
{
	glm::vec3								color({0, 0, 0});
	glm::vec3								A({0, 0, 0});
	glm::vec3								B({1, 0, 0});
	glm::vec3								C({1, 1, 0});
	glm::vec3								D({0, 1, 0});
	glm::vec3								E({0, 0, 1});
	glm::vec3								F({1, 0, 1});
	glm::vec3								G({1, 1, 1});
	glm::vec3								H({0, 1, 1});
	glm::vec2								T_A({0, 0});
	glm::vec2								T_B({1, 0});
	glm::vec2								T_C({1, 1});
	glm::vec2								T_D({0, 1});
	std::vector<std::array<glm::vec3, 6>>	faces;
	std::vector<glm::vec2>					texture_mapping;

	faces =
	{
		{A, C, B, A, D, C}, // Front face
		{B, G, F, B, C, G}, // Right face
		{F, H, E, F, G, H}, // Back face
		{E, D, A, E, H, D}, // Left face
		{E, B, F, E, A, B}, // Top face
		{G, D, H, G, C, D}  // Bottom face
	};
	texture_mapping = {T_A, T_C, T_B, T_A, T_D, T_C}; // Texture coordinates for each face
	for (auto& face : faces)
		for (size_t i = 0; i < face.size(); ++i)
		{
			Vertex v = {face[i] + pos, color, texture_mapping[i], i % 2};
			this->vertices.push_back(v);
		}
}


// Getters
std::vector<Vertex>	Voxel::getVertices(void) const
{
	return (this->vertices);
}
