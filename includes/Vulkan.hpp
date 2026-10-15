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

struct QueueFamilyIndices {
	std::optional<uint32_t> graphicsFamily;
	std::optional<uint32_t> presentFamily;

	bool isComplete() {
		return graphicsFamily.has_value() && presentFamily.has_value();
	}
};

struct SwapChainSupportDetails {
	VkSurfaceCapabilitiesKHR capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};


class VulkanApp
{
private:
	GLFWwindow						*window;

	bool							framebufferResized = false;
	uint32_t						currentFrame;
	uint32_t						mipLevels;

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
<<<<<<< Updated upstream
	void setupDebugMessenger();

	//surface.cpp
	void createSurface();
=======
	bool checkValidationLayerSupport();
	void setupDebugMessenger();
>>>>>>> Stashed changes

	//device.cpp
	void pickPhysicalDevice();
	void createLogicalDevice();
	bool		isDeviceSuitable(VkPhysicalDevice device);
	QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
	bool	checkDeviceExtensionSupport(VkPhysicalDevice device);
	VkSampleCountFlagBits getMaxUsableSampleCount();
	uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

	//swapchain.cpp
	void createSwapChain();
	void recreateSwapChain();
	void cleanupSwapChain();
	VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
	SwapChainSupportDetails VulkanApp::querySwapChainSupport(VkPhysicalDevice device);
	VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features);
	VkFormat VulkanApp::findDepthFormat();
	void createRenderPass();

	//pipeline.cpp
	void createGraphicsPipeline();

	//image.cpp
	void createImage(uint32_t width, uint32_t height, uint32_t mipLevels, VkSampleCountFlagBits numSamples, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory);
	VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, uint32_t mipLevels);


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