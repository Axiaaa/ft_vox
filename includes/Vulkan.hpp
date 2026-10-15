#ifndef VULKAN_HPP
# define VULKAN_HPP

#include "ft_vox.hpp"


const std::vector<const char*> validationLayers = {
	"VK_LAYER_KHRONOS_validation"
};

const std::vector<const char*> deviceExtensions = {
	VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

#ifdef NDEBUG
	const bool enableValidationLayers = false;
#else
	const bool enableValidationLayers = true;
#endif


class VulkanApp
{
private:
	uint32_t						currentFrame;
	uint32_t						mipLevels;
	bool							framebufferResized = false;

	VkInstance						instance;
	VkDebugUtilsMessengerEXT		debugMessenger;
	VkSurfaceKHR					surface;
	
	VkPhysicalDevice				physicalDevice = VK_NULL_HANDLE;
	VkSampleCountFlagBits			msaaSamples = VK_SAMPLE_COUNT_1_BIT;
	VkDevice						device;
	
	VkQueue							graphicsQueue;
	VkQueue							presentQueue;
	
	VkSwapchainKHR					swapChain;
	VkFormat						swapChainImageFormat;
	VkExtent2D						swapChainExtent;
	
	VkRenderPass					renderPass;
	VkDescriptorPool				descriptorPool;
	VkDescriptorSetLayout			descriptorSetLayout;
	VkPipelineLayout				pipelineLayout;
	VkPipeline						graphicsPipeline;
	
	VkCommandPool					commandPool;

	VkImage							colorImage;
	VkDeviceMemory					colorImageMemory;
	VkImageView						colorImageView;
	
	VkImage							depthImage;
	VkDeviceMemory					depthImageMemory;
	VkImageView						depthImageView;
	
	VkImage							textureImage;
	VkDeviceMemory					textureImageMemory;
	VkImageView						textureImageView;
	VkSampler						textureSampler;
	VkBuffer						vertexBuffer;
	VkDeviceMemory					vertexBufferMemory;
	VkBuffer						indexBuffer;
	VkDeviceMemory					indexBufferMemory;
	

	std::vector<Vertex>				vertices;
	std::vector<uint32_t>			indices;

	std::vector<VkImage>			swapChainImages;
	std::vector<VkImageView>		swapChainImageViews;
	std::vector<VkFramebuffer>		swapChainFramebuffers;
	std::vector<VkBuffer>			uniformBuffers;
	std::vector<VkDeviceMemory>		uniformBuffersMemory;
	std::vector<void*>				uniformBuffersMapped;
	std::vector<VkDescriptorSet>	descriptorSets;
	std::vector<VkCommandBuffer>	commandBuffers;
	std::vector<VkSemaphore>		imageAvailableSemaphores;
	std::vector<VkSemaphore>		renderFinishedSemaphores;
	std::vector<VkFence>			inFlightFences;

	//instance.cpp
	void createInstance();
	bool checkValidationLayerSupport();
	std::vector<const char*> getRequiredExtensions();
	void setupDebugMessenger();
	void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
	VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger);
	static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData);

	//surface.cpp
	void createSurface();

	//device.cpp
	void pickPhysicalDevice();
	void createLogicalDevice();

	//swapchain.cpp
	void createSwapChain();
	void createImageViews();
	void createRenderPass();

	//pipeline.cpp
	void createGraphicsPipeline();

	//commands.cpp
	void createCommandPool();
	void createCommandBuffers();

	//ressources.cpp
	void createColorResources();
	void createDepthResources();

	//framebuffer.cpp
	void createFramebuffers();

	//texture.cpp
	void createTextureImage();
	void createTextureImageView();
	void createTextureSampler();

	//voxel.cpp -> Code métier donc hors de la classe vulkan
	void loadVoxels();

	//buffers.cpp
	void createVertexBuffer();
	void createIndexBuffer();
	void createUniformBuffers();

	//descriptors.cpp
	void createDescriptorSetLayout();
	void createDescriptorPool();
	void createDescriptorSets();
	
	//sync.cpp
	void createSyncObjects();

public:
	VulkanApp();
	~VulkanApp();

};


#endif VULKAN_HPP