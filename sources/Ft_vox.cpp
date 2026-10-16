#include "ft_vox.hpp"
#include "ft_vox.hpp"

ft_vox::ft_vox()
{
}

ft_vox::~ft_vox()
{
	delete VkApp;
	glfwDestroyWindow(window);
	glfwTerminate();
}

void ft_vox::mainLoop() {
	Camera*	camera = new Camera();
	glfwSetWindowUserPointer(window, camera);
	while (!glfwWindowShouldClose(window)) {
		handle_events(camera, window);
		glfwPollEvents();

		double currentTime = glfwGetTime();
		frameCount++;

		double elapsed = currentTime - lastTime;
		if (elapsed >= 1.0) {
			double fps = frameCount / elapsed;
			double frameTimeMs = 1000.0 * elapsed / frameCount;

			std::string title = "ft_vox - " + std::to_string((int)fps)
							+ " FPS (" + std::to_string(frameTimeMs).substr(0, 5) + " ms)";
			glfwSetWindowTitle(window, title.c_str());

			frameCount = 0;
			lastTime = currentTime;
		}
		this->VkApp->drawFrame(camera);
	}
	this->VkApp->vkWait();
	delete camera;
}

void ft_vox::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	framebufferResized = true;
}

void ft_vox::initWindow() {
	glfwInit();

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

	window = glfwCreateWindow(WIDTH, HEIGHT, "Ft_vox", nullptr, nullptr);
	glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetKeyCallback(window, key_callback);
}

//Useless for now but might be used later to catch initialized stuff from Vulkan
void ft_vox::initVulkan()
{
	VkApp = new VulkanApp(this->window);
}


void ft_vox::run() {
	initWindow();
	initVulkan();
	mainLoop();
}