/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Voxel.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 14:35:34 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/14 15:45:43 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef VOXEL_HPP
# define VOXEL_HPP

# include "ft_vox.hpp"

class Voxel
{
	private:
		glm::vec3			pos;
		// Texture[3]			textures;
		std::vector<Vertex>	vertices;

	public:
		Voxel(glm::vec3 pos);
		~Voxel(void) {};

		std::vector<Vertex>	getVertices(void) const;
};

#endif
