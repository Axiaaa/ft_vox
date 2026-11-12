#ifndef VOX_IM_GUI_HPP
#define VOX_IM_GUI_HPP


# include "vulkan/vulkan_core.h"
#include <iostream>


class VoxGui
{
	private:
    	VoxGui() {}

	public:
    	VoxGui(const VoxGui&) = delete;
	    VoxGui& operator=(const VoxGui&) = delete;

		inline static VkAllocationCallbacks*   Allocator = nullptr;
		inline static VkInstance               Instance = VK_NULL_HANDLE;
		inline static VkPhysicalDevice         PhysicalDevice = VK_NULL_HANDLE;
		inline static VkDevice                 Device = VK_NULL_HANDLE;
		inline static uint32_t                 QueueFamily = (uint32_t)-1;
		inline static VkQueue                  Queue = VK_NULL_HANDLE;
		inline static VkPipelineCache          PipelineCache = VK_NULL_HANDLE;
		inline static VkDescriptorPool         DescriptorPool = VK_NULL_HANDLE;
		inline static uint32_t                 MinImageCount = 2;
		inline static bool                     SwapChainRebuild = false;
		inline static float					   main_scale = 0.f;
		inline static VkRenderPass				RenderPass = VK_NULL_HANDLE;
		inline static VkSampleCountFlagBits		msaaSamples = VK_SAMPLE_COUNT_1_BIT;
		inline static bool						ShouldDraw = false;

		static void check_vk_result(VkResult err)
		{
			    if (err == VK_SUCCESS)
			        return;
			    std::cerr << "[vulkan] Error: VkResult =" << err << std::endl;
			    if (err < 0)
			        throw("Vulkan Error");
		}

};

#endif
