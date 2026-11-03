/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Chunk.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:34:11 by qpupier           #+#    #+#             */
/*   Updated: 2026/11/02 19:55:48 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHUNK_HPP
# define CHUNK_HPP

# include "Voxel.hpp"
# include <optional>

# define CHUNK_SIZE 32
# define CHUNK_HEIGHT 256

class Chunk
{
	public:
		Chunk() {};
		~Chunk() {};

		void generate(); //Populate the chunk with voxels
		unsigned char	isVoxelVisible(int x, int y, int z, int face);
		std::vector<std::vector<std::vector<Voxel*>>> voxels;
};

#endif
