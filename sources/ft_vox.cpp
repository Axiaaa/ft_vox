#include "ft_vox.hpp"

ft_vox::ft_vox(/* args */)
{
}

ft_vox::~ft_vox()
{
	glfwDestroyWindow(window);
	glfwTerminate();
}