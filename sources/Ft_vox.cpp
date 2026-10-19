#include "ft_vox.hpp"

ft_vox::ft_vox(): _frameCount(0), _deltaTime(0.f) , _lastTime(0.f)
{
}

ft_vox::~ft_vox()
{
	delete _vkApp;
	glfwDestroyWindow(_window);
	glfwTerminate();
}

void ft_vox::mainLoop() {
	Camera*	camera = new Camera();
	glfwSetWindowUserPointer(_window, camera);
	_fpsTime = glfwGetTime();
	while (!glfwWindowShouldClose(_window)) {
		handle_events(camera, _window);
		glfwPollEvents();
		
		double currentTime = glfwGetTime();
		double dt = currentTime - _lastTime;
		_lastTime = currentTime;
		camera->setDeltaTime(dt);

		_frameCount++;

		double elapsed = currentTime - _fpsTime;
		if (elapsed >= 1.0) {
			double fps = _frameCount / elapsed;
			double avgMs = elapsed / _frameCount * 1000.0;

			char title[128];
			snprintf(title, sizeof(title),
					"ft_vox - %.0f FPS (avg %.2f ms)", fps, avgMs);
			glfwSetWindowTitle(_window, title);

			_frameCount = 0;
			_fpsTime = currentTime;
		}
		this->_vkApp->drawFrame(camera);
	}
	this->_vkApp->vkWait();
	delete camera;
}

void ft_vox::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	framebufferResized = true;
}

void ft_vox::initWindow() {
	glfwInit();

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

	_window = glfwCreateWindow(WIDTH, HEIGHT, "Ft_vox", nullptr, nullptr);
	glfwSetFramebufferSizeCallback(_window, framebufferResizeCallback);
	glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(_window, mouse_callback);
	glfwSetKeyCallback(_window, key_callback);
}

//Useless for now but might be used later to catch initialized stuff from Vulkan
void ft_vox::initVulkan()
{
	_vkApp = new VulkanApp(this->_window);
}


void ft_vox::run() {
	initWindow();
	initVulkan();
	mainLoop();
}