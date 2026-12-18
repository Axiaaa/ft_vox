#ifndef VOX_IM_GUI_HPP
#define VOX_IM_GUI_HPP


# include "glm/ext/vector_float3.hpp"
# include "imgui.h"
# include "vulkan/vulkan_core.h"
# include <cstddef>
# include <iostream>
# include "ft_vox.hpp"

class VoxGui
{
	private:
		VoxGui() {}

	public:
		VoxGui(VoxGui &&) = delete;
		VoxGui &operator=(VoxGui &&) = delete;
		VoxGui(const VoxGui &) = delete;
		VoxGui &operator=(const VoxGui &) = delete;

		inline static VkAllocationCallbacks *Allocator = nullptr;
		inline static VkInstance Instance = VK_NULL_HANDLE;
		inline static VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
		inline static VkDevice Device = VK_NULL_HANDLE;
		inline static uint32_t QueueFamily = (uint32_t)-1;
		inline static VkQueue Queue = VK_NULL_HANDLE;
		inline static VkPipelineCache PipelineCache = VK_NULL_HANDLE;
		inline static VkDescriptorPool DescriptorPool = VK_NULL_HANDLE;
		inline static uint32_t MinImageCount = 2;
		inline static bool SwapChainRebuild = false;
		inline static float main_scale = 0.f;
		inline static VkRenderPass RenderPass = VK_NULL_HANDLE;
		inline static VkSampleCountFlagBits msaaSamples = VK_SAMPLE_COUNT_1_BIT;
		inline static bool ShouldDraw = false;

		inline static float fpsCount = 0.f;
		inline static float latency = 0.f;
		inline static size_t vertices = 0;
		inline static glm::vec3 pos = {};
		inline static const char* _seed = 0;

		inline static float			posToTP[3];
		inline static bool		shouldTp = false;

		inline static std::string      gpuName;
		inline static std::string      vkApiVersion;

		inline static int         renderDistance = RENDER_DISTANCE;
		inline static bool        shouldUpdateRenderDistance = false;
		inline static int         visibleChunksNbr = 0;
		inline static int         cachedChunksNbr = 0;
		inline static int 		  speed = MAX_SPEED;

		static void check_vk_result(VkResult err) {
			if (err == VK_SUCCESS)
				return;
			std::cerr << "[vulkan] Error: VkResult =" << err << std::endl;
			if (err < 0)
			{
				std::cerr << "Terminating due to Vulkan error." << std::endl;
				exit(-1);
			}
		}

		static void gui()
		{
			//Debug
			ImGui::SetNextWindowPos(ImVec2(60, 60));
			ImGui::SetNextWindowSize(ImVec2(400, 140));
			ImGui::Begin("VoxGui", nullptr, ImGuiWindowFlags_NoResize);
			ImGui::Text("FPS: %.f", fpsCount);
			ImGui::Text("Average frametime: %3f", latency);
			ImGui::Text("Drawn Vertices: %zu", vertices);
			ImGui::NewLine();

			ImGui::Text("GPU: %s", gpuName.c_str());
			ImGui::Text("Vulkan API: %s", vkApiVersion.c_str());
			ImGui::End();

			//Coordinates
			ImGui::SetNextWindowPos(ImVec2(60, 220));
			ImGui::SetNextWindowSize(ImVec2(400, 270));
			ImGui::Begin("Coordinates", nullptr, ImGuiWindowFlags_NoResize);
			ImGui::Text("X %.2f", pos.x);
			ImGui::Text("Y %.2f", pos.y);
			ImGui::Text("Z %.2f", pos.z);
			ImGui::Text("\n");


			ImGui::Text("Enter coordinates");
			ImGui::InputFloat3("", posToTP, "%.1f");
			if (ImGui::Button("TP !"))
				shouldTp = true;
			ImGui::Text("\n");
			ImGui::Text("Seed: %s", _seed);
			ImGui::SameLine();
			if (ImGui::Button("Copy##seed"))
				ImGui::SetClipboardText(_seed);
			ImGui::Text("\n");
			ImGui::Text("Current biome: %s", World::getBiomeName(pos.x, pos.z).c_str());

			ImGui::SliderInt("Speeding", &speed, 20, 400);
			ImGui::End();

			//Render Distance
			ImGui::SetNextWindowPos(ImVec2(60, 220 + 300 + 20));
			ImGui::SetNextWindowSize(ImVec2(400, 90));
			ImGui::Begin("Chunks", nullptr, ImGuiWindowFlags_NoResize);
			ImGui::Text("Visible chunks: %d", visibleChunksNbr);
			if (ImGui::SliderInt("Render Distance", &renderDistance, 5, 42))
				shouldUpdateRenderDistance = true;
			ImGui::Text("Cached chunks: %d", cachedChunksNbr);
			ImGui::End();
		}

		static void drawCrosshair()
		{
			ImDrawList* draw = ImGui::GetForegroundDrawList();
			ImVec2 center = ImGui::GetMainViewport()->GetCenter();

			const float thickness = 10.0f;
			const float size = 5.0f;
			const ImU32 color = IM_COL32(255, 255, 255, 150);

			draw->AddLine(ImVec2(center.x - size, center.y),
						ImVec2(center.x + size, center.y), color, thickness);
			draw->AddLine(ImVec2(center.x, center.y - size),
						ImVec2(center.x, center.y + size), color, thickness);
		}

};


#endif

