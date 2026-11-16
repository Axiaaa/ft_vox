#include "ft_vox.hpp"
#include "Chunk.hpp"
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
	glfwDestroyWindow(_window);
	glfwTerminate();
}

void ft_vox::mainLoop() {
	Camera*	camera = new Camera();
	glfwSetWindowUserPointer(_window, camera);
	_fpsTime = glfwGetTime();
	World world;
	glm::vec2 relative_pos, last_pos;

	bool show_demo_window = true;
    bool show_another_window = false;
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
	while (!glfwWindowShouldClose(_window)) {
		handle_events(camera, _window);
		glfwPollEvents();

		double currentTime = glfwGetTime();
		double dt = currentTime - _lastTime;
		_lastTime = currentTime;
		camera->setDeltaTime(dt);

		if (VoxGui::ShouldDraw) {
	  		ImGui_ImplVulkan_NewFrame();
	        ImGui_ImplGlfw_NewFrame();
	        ImGui::NewFrame();
	        if (show_demo_window)
	            ImGui::ShowDemoWindow(&show_demo_window);
	        ImGui::Render();
		}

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
	VoxGui::main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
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

void ft_vox::initImGui()
{
	IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();
    //style.FontSizeBase = 16.0f;           // Default to 13.0f when unspecified, which allows crisp legacy font for non-4K screens.
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    // Setup scaling
    style.ScaleAllSizes(VoxGui::main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = VoxGui::main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForVulkan(this->_window, true);
    ImGui_ImplVulkan_InitInfo init_info = {};
    // init_info.ApiVersion = VK_API_VERSION_1_4;              // Pass in your value of VkApplicationInfo::apiVersion, otherwise will default to header version.
    init_info.Instance       = VoxGui::Instance;
    init_info.PhysicalDevice = VoxGui::PhysicalDevice;
    init_info.Device         = VoxGui::Device;
    init_info.QueueFamily    = VoxGui::QueueFamily;
    init_info.Queue          = VoxGui::Queue;
    init_info.MinImageCount  = 2;
    init_info.ImageCount     = VoxGui::MinImageCount;   // your swapChainImages.size()
    init_info.DescriptorPoolSize = 8;        // lets ImGui create its own pool (recent imgui versions)
    init_info.PipelineInfoMain.RenderPass  = VoxGui::RenderPass;   // VulkanApp's render pass
    init_info.PipelineInfoMain.Subpass     = 0;
    init_info.PipelineInfoMain.MSAASamples = VoxGui::msaaSamples;  // must match your pass
    init_info.CheckVkResultFn = VoxGui::check_vk_result;
    ImGui_ImplVulkan_Init(&init_info);
}

void ft_vox::run() {
	initWindow();
	initVulkan();
	initImGui();
	mainLoop();
}

void ft_vox::ChunkUpdate(glm::ivec2 relative_pos, World& world)
{
	std::vector<Chunk*> new_chunks = world.updateVisibleChunks(relative_pos);
	for (Chunk* it : new_chunks)
	{
		this->_vkApp->vkCreateChunkBuffers(it);
	}
}
