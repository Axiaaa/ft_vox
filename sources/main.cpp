/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lcamerly <lcamerly@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:05:10 by qpupier           #+#    #+#             */
/*   Updated: 2026/10/19 11:08:35 by lcamerly         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Chunk.hpp"
#include "VoxGui.hpp"
#include "ft_vox.hpp"
#include <cstddef>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <string>

bool	framebufferResized = false;
unsigned long long int seed = 0;

int	main(int ac, char **av)
{
	ft_vox	app;
	srand(time(NULL));

	try
	{
		if (ac == 2)
		{
   			std::hash<std::string> hash_fn;
      		VoxGui::_seed = av[1];
			seed =  hash_fn(av[1]);
		}
		else
		{
			seed = random();
			auto str = to_string(seed);
			VoxGui::_seed = str.c_str();
		}
		app.run();
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
