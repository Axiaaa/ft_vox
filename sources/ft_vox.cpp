#include "ft_vox.hpp"
#include "ft_vox.hpp"

ft_vox::ft_vox()
{
}

ft_vox::~ft_vox()
{
	if (VkApp) {
		VkApp->vkWait();
		delete VkApp;       // runs ~VulkanApp now, window still alive
		VkApp = nullptr;
	}
	glfwDestroyWindow(window);
	glfwTerminate();
}

void ft_vox::mainLoop() {
		t_param *p;
		p = (t_param *)malloc(sizeof(t_param));
		p->camera = (t_camera *)malloc(sizeof(t_camera));
		p->camera->pos = glm::vec3(0.5f, -2.f, -5.0f);
		p->camera->dir = glm::vec3(0.0f, 0.0f, 1.0f);
		p->camera->up = glm::vec3(0.0f, -1.0f, 0.0f);
		p->camera->yaw = 0.0f;
		glfwSetWindowUserPointer(window, p);
		while (!glfwWindowShouldClose(window)) {
			handle_events(p, window);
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
			(*VkApp).drawFrame(p);
		}

		(*VkApp).vkWait();
	}

void ft_vox::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	framebufferResized = true;
}

void ft_vox::initWindow() {
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Ft_vox", nullptr, nullptr);
    // glfwSetWindowUserPointer(window, this);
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