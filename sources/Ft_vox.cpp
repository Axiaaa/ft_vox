#include "ft_vox.hpp"
#include "VulkanApp.hpp"
#include "VoxGui.hpp"
#include "World.hpp"
#include "glm/fwd.hpp"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"

ft_vox::ft_vox(): _frameCount(0), _deltaTime(0.f) , _lastTime(0.f)
{
}

ft_vox::~ft_vox()
{
	delete _vkApp;
	delete _camera;
	glfwDestroyWindow(_window);
	glfwTerminate();
}

void ft_vox::mainLoop() {
	_fpsTime = glfwGetTime();
	World world;
	t_event_pointers event_pointers = {_camera, &world};
	glfwSetWindowUserPointer(_window, &event_pointers);
	glm::vec2 relative_pos, last_pos;

	bool show_demo_window = false;
	while (!glfwWindowShouldClose(_window)) {
		handle_events(_camera, _window);
		glfwPollEvents();

		double currentTime = glfwGetTime();
		double dt = currentTime - _lastTime;
		_lastTime = currentTime;
		_camera->setDeltaTime(dt);

	 	relative_pos = World::get_relative_position(_camera->getPos());

		if (VoxGui::ShouldDraw) {
			VoxGui::pos = _camera->getPos();
			VoxGui::cachedChunksNbr = world.getCacheSize();
			if (VoxGui::shouldTp)
			{
				if (VoxGui::posToTP[0] > 16384)
					VoxGui::posToTP[0] = 16384;
				else if (VoxGui::posToTP[0] < -16384)
					VoxGui::posToTP[0] = -16384;
				if (VoxGui::posToTP[1] > 256)
					VoxGui::posToTP[1] = 256;
				else if (VoxGui::posToTP[1] < -256)
					VoxGui::posToTP[1] = -256;
				if (VoxGui::posToTP[2] > 16384)
					VoxGui::posToTP[2] = 16384;
				else if (VoxGui::posToTP[2] < -16384)
					VoxGui::posToTP[2] = -16384;
				_camera->setPos({VoxGui::posToTP[0], VoxGui::posToTP[1], VoxGui::posToTP[2]});
				VoxGui::shouldTp = !VoxGui::shouldTp;
			}
			if (VoxGui::shouldUpdateRenderDistance)
			{
				world.updateRenderDistance(VoxGui::renderDistance, _vkApp, relative_pos);
				VoxGui::shouldUpdateRenderDistance = !VoxGui::shouldUpdateRenderDistance;
			}
			ImGui_ImplVulkan_NewFrame();
			ImGui_ImplGlfw_NewFrame();
			ImGui::NewFrame();
			VoxGui::gui();
			if (show_demo_window)
				ImGui::ShowDemoWindow(&show_demo_window);
			ImGui::Render();
		}

		_frameCount++;
		world.updateVisibleChunks(relative_pos, _vkApp);

		double elapsed = currentTime - _fpsTime;
		if (elapsed >= 1.0) {
			VoxGui::latency = elapsed / _frameCount * 1000.0;
			VoxGui::fpsCount = _frameCount / elapsed;

			_frameCount = 0;
			_fpsTime = currentTime;
		}
		this->_vkApp->drawFrame(_camera, &world);

		if (last_pos != relative_pos) {
			std::vector<Chunk*> leaving;
			for (const auto& [coords, chunk] : world.getAllChunks())
				if (!world.is_in_render_box(coords, relative_pos))
					leaving.push_back(chunk);
			for (Chunk* c : leaving)
				world.addCachedChunk(c);
			world.updateCache(_vkApp, relative_pos);
		}
		last_pos = relative_pos;
	}
	this->_vkApp->vkWait();
	this->_vkApp->freeVkWorld(&world);
}

void ft_vox::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	framebufferResized = true;
}

void ft_vox::initWindow() {
	glfwInit();

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	VoxGui::main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
	int count = 0;
	auto monitor = glfwGetMonitors(&count);
	if (!monitor) {
		std::cerr << "Failed to get monitors" << std::endl;
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	const GLFWvidmode* mode = glfwGetVideoMode(monitor[0]);

	glfwWindowHint(GLFW_RED_BITS, mode->redBits);
	glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
	glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
	glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

	_window = glfwCreateWindow(mode->width, mode->height, "ft_vox", nullptr, nullptr);

	glfwSetFramebufferSizeCallback(_window, framebufferResizeCallback);
	glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(_window, mouse_callback);
	glfwSetMouseButtonCallback(_window, mouse_button_callback);
	glfwSetKeyCallback(_window, key_callback);
	glfwSetScrollCallback(_window, handle_scroll);
}

//Useless for now but might be used later to catch initialized stuff from Vulkan
void ft_vox::initVulkan()
{
	_vkApp = new VulkanApp(this->_window);
}

void ft_vox::initImGui()
{
	IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    style.ScaleAllSizes(VoxGui::main_scale);
    style.FontScaleDpi = VoxGui::main_scale;

    ImGui_ImplGlfw_InitForVulkan(this->_window, true);
    ImGui_ImplVulkan_InitInfo init_info = {};
    init_info.Instance       = VoxGui::Instance;
    init_info.PhysicalDevice = VoxGui::PhysicalDevice;
    init_info.Device         = VoxGui::Device;
    init_info.QueueFamily    = VoxGui::QueueFamily;
    init_info.Queue          = VoxGui::Queue;
    init_info.MinImageCount  = 2;
    init_info.ImageCount     = VoxGui::MinImageCount;
    init_info.DescriptorPoolSize = 8;
    init_info.PipelineInfoMain.RenderPass  = VoxGui::RenderPass;
    init_info.PipelineInfoMain.Subpass     = 0;
    init_info.PipelineInfoMain.MSAASamples = VoxGui::msaaSamples;
    init_info.CheckVkResultFn = VoxGui::check_vk_result;
    ImGui_ImplVulkan_Init(&init_info);
}

void ft_vox::run() {
	this->_camera = new Camera;
	initWindow();
	initVulkan();
	initImGui();
	mainLoop();
}

