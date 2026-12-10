#include "ft_vox.hpp"

void	VulkanApp::createSurface() {
	if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
		exitWithError("failed to create window surface!");
	}
}