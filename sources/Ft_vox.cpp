#include "ft_vox.hpp"
#include "Chunk.hpp"
#include "VulkanApp.hpp"
#include "World.hpp"
#include "glm/fwd.hpp"
#include <vulkan/vulkan_core.h>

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
	World world;
	glm::vec2 relative_pos, last_pos;
	while (!glfwWindowShouldClose(_window)) {
		handle_events(camera, _window);
		glfwPollEvents();

		double currentTime = glfwGetTime();
		double dt = currentTime - _lastTime;
		_lastTime = currentTime;
		camera->setDeltaTime(dt);

		_frameCount++;
	 	relative_pos = World::get_relative_position(camera->getPos());
		ChunkUpdate(relative_pos, world);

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
		this->_vkApp->drawFrame(camera, &world);

		if (last_pos != relative_pos) {
			std::vector<Chunk*> toRemove;
			for (auto [coords, chunk] : world.getAllChunks())
				if (!World::is_in_render_box(coords, relative_pos))
					toRemove.push_back(chunk);
			for (auto c : toRemove)
			{
				this->_vkApp->scheduleChunkDestroy(c);
	    		world.removeChunk(c);
			}
		}
		last_pos = relative_pos;
	}
	this->_vkApp->vkWait();
	this->_vkApp->freeWorld(&world);
	delete camera;
}

void ft_vox::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	framebufferResized = true;
}

void ft_vox::initWindow() {
	glfwInit();

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	int count = 0;
	auto monitor = glfwGetMonitors(&count);
	if (!monitor) throw std::runtime_error("GLFW wasn't able to find a monitor");

	const GLFWvidmode* mode = glfwGetVideoMode(monitor[0]);

	glfwWindowHint(GLFW_RED_BITS, mode->redBits);
	glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
	glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
	glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);


	_window = glfwCreateWindow(mode->width, mode->height, "Ft_vox", nullptr, nullptr);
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

void ft_vox::ChunkUpdate(glm::ivec2 relative_pos, World& world)
{

	std::vector<Chunk*> new_chunks = world.updateVisibleChunks(relative_pos);
	for (Chunk* it : new_chunks)
			this->_vkApp->vkCreateChunkBuffers(it);
}
