/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kunfandi <kunfandi@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:06:38 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/17 23:30:43 by kunfandi         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_HPP
# define DEFINES_HPP

// General
# define PROJECT_NAME "Ft_vox"
# define WIDTH 800
# define HEIGHT 600
# define MAX_FRAMES_IN_FLIGHT 2

// Chunk
# define CHUNK_SIZE 32
# define CHUNK_HEIGHT 256

// Camera
# define FOV 80
# define NEAR 0.1f
# define FAR 10000.f
# define SPEED 1
# define MAX_SPEED 20 * SPEED
# define SENSITIVITY 0.003f
# define DEFAULT_POS glm::vec3(0, -4.2f, 0)
# define DEFAULT_DIR glm::vec3(0.0f, 0.0f, 1.0f)
# define DEFAULT_UP glm::vec3(0.0f, -1.0f, 0.0f)
# define EPSILON 0.001f

// World
# define RENDER_DISTANCE 15
# define CACHE_SIZE 7
# define BREAK_DISTANCE 5
# define FOG_START 0.7f
# define FOG_END 0.95f

// Biomes
# define BASE 100
# define TRANSITION_DISTANCE 10
# define EXTENDED_SIZE CHUNK_SIZE + (TRANSITION_DISTANCE + 1) * 2

#endif
