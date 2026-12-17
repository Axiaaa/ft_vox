/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 14:05:10 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/16 19:29:40 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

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
	std::string seedText;
	srand(time(NULL));

	srand(time(nullptr));
	try
	{	
		ac == 2 ? (seedText = av[1]) : (seedText = to_string(random()));
		std::hash<std::string> hasher;
		seed = hasher(seedText);
		VoxGui::_seed = seedText.c_str();
		app.run();
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
