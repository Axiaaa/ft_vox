/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_vox.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 13:00:49 by qpupier           #+#    #+#             */
/*   Updated: 2026/12/11 20:08:40 by qpupier          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLFW_INCLUDE_VULKAN
# define GLFW_INCLUDE_VULKAN
# include <GLFW/glfw3.h>
#endif

#ifndef FT_VOX_HPP
# define FT_VOX_HPP



# include <vector>
# include <map>

# include "VulkanApp.hpp"
# include "Camera.hpp"

const unsigned long long int SEED = 123456;

extern bool			framebufferResized;

void	mouse_callback(GLFWwindow *window, double xpos, double ypos);
void	key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
void	handle_events(Camera* camera, GLFWwindow *window);
void	handle_scroll(GLFWwindow *window, double xoffset, double yoffset);


std::vector<char> readFile(const std::string& filename);

class	ft_vox
{
	private:
		GLFWwindow*	_window = nullptr;
		Camera*		_camera = nullptr;
		VulkanApp*	_vkApp = nullptr;
		double		_lastTime;
		double		_fpsTime;
		int			_frameCount;
		double		_deltaTime;


		void	initWindow();
		void	mainLoop();
		void	initVulkan();
		void	initImGui();

		void ChunkUpdate(glm::ivec2 relative_pos, World& world, Camera* cam);

		static void	framebufferResizeCallback(GLFWwindow* window, int width, int height);

	public:
		ft_vox();
		~ft_vox();

		void run();
};

#endif
