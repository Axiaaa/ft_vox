/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Voxel.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 14:35:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/03 16:41:17 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef VOXEL_HPP
# define VOXEL_HPP

#include "Vertex.hpp"

typedef enum e_faces
{
	FRONT,
	RIGHT,
	BACK,
	LEFT,
	TOP,
	BOTTOM
}	t_faces;



const std::vector<std::vector<unsigned char>>	voxelsTextures = {
	{0, 0, 0, 0, 0, 0}, // Dirt
	{1, 1, 1, 1, 0, 0}, // Grass
	{2, 2, 2, 2, 2, 2}, // Basalt
};

typedef enum e_voxel_type
{
	VOXEL_DIRT,
	VOXEL_GRASS,
	VOXEL_BASALT,
}	t_voxel_type;

class Voxel
{
	private:
		glm::vec3			pos;
		std::vector<std::vector<Vertex>>	vertices;

	public:
		Voxel(glm::vec3 pos, t_voxel_type type);
		~Voxel(void) {};

		std::vector<std::vector<Vertex>>	getVertices(void) const;
};

#endif
