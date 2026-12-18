#ifndef VULKAN_HPP
# define VULKAN_HPP

# include "Camera.hpp"
# include "World.hpp"
#include "glm/fwd.hpp"
# include "glm_inc.hpp"
# include "Vertex.hpp"

#include <GLFW/glfw3.h>
# include <optional>
# include <vulkan/vulkan_core.h>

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


struct UniformBufferObject {
	alignas(16) glm::mat4 model;
	alignas(16) glm::mat4 view;
	alignas(16) glm::mat4 proj;
	alignas(16) glm::vec3 cameraPos;
	alignas(4) int fogStart;
	alignas(4) int fogEnd;
};

struct PendingDelete {
	VkBuffer vertexBuf, indexBuf;
	VkDeviceMemory vertexMem, indexMem;
	uint32_t framesLeft;
};

class VulkanApp
{
	private:
		GLFWwindow						*window;
		std::vector<PendingDelete>		deleteQueue;

		uint32_t						currentFrame;
		uint32_t						mipLevels;

		VkInstance						instance;
		VkDebugUtilsMessengerEXT		debugMessenger;
		VkSurfaceKHR					surface;

		VkPhysicalDevice				physicalDevice;
		VkSampleCountFlagBits			msaaSamples;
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


		uint32_t						_layerCount;
		VkImage							textureImage;
		VkDeviceMemory					textureImageMemory;
		VkImageView						textureImageView;
		VkSampler						textureSampler;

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

		VkImage							skyboxImage;
		VkDeviceMemory					skyboxImageMemory;
		VkImageView						skyboxImageView;
		VkSampler						skyboxSampler;
		VkDescriptorSetLayout			skyboxDescriptorSetLayout;
		VkDescriptorSet					skyboxDescriptorSet;
		VkPipelineLayout				skyboxPipelineLayout;
		VkPipeline						skyboxPipeline;

		//instance.cpp
		void createInstance();
		void setupDebugMessenger();
		void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator);

		//surface.cpp
		void createSurface();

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
		SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
		VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features);
		VkFormat findDepthFormat();
		void createRenderPass();

		//pipeline.cpp
		void createGraphicsPipeline();

		//image.cpp
		void createImageViews();
		void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mipLevels);
		void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);
		void createImage(uint32_t width, uint32_t height, uint32_t mipLevels, uint32_t layerCount, VkSampleCountFlagBits numSamples, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory);
		VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, uint32_t mipLevels, uint32_t layerCount);
		VkShaderModule createShaderModule(const std::vector<char>& code);

		//commands.cpp
		void createCommandPool();
		void createCommandBuffers();
		VkCommandBuffer beginSingleTimeCommands();
		void endSingleTimeCommands(VkCommandBuffer commandBuffer);
		void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex, World *world, Camera* camera);

		//ressources.cpp
		void createColorResources();
		void createDepthResources();

		//framebuffer.cpp
		void createFramebuffers();

		//texture.cpp
		void createTextureImage();
		void createTextureImageView();
		void createTextureSampler();
		void generateMipmaps(VkImage image, VkFormat imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels);

		//voxel.cpp -> Code métier donc hors de la classe vulkan
		// void	loadVoxel(glm::vec3 pos, std::unordered_map<Vertex, uint32_t>& uniqueVertices);


		//buffers.cpp
		// void createVertexBuffer();
		// void createIndexBuffer();
		void createUniformBuffers();
		void updateUniformBuffer(uint32_t currentImage, Camera* camera, World* world);
		void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
		void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);

		//descriptors.cpp
		void createDescriptorSetLayout();
		void createDescriptorPool();
		void createDescriptorSets();

		//sync.cpp
		void createSyncObjects();


		void collectDeleteQueue();

		//Skybox
		void createSkyboxImage();
		void createSkyboxDescriptors();
		void createSkyboxPipeline();

		void exitWithError(const std::string& message);

	public:
		VulkanApp(GLFWwindow *w);
		VulkanApp();
		~VulkanApp();
		void cleanup();

		void	freeVkWorld(World *world);
		void	drawFrame(Camera* camera, World *world);
		void	vkCreateChunkBuffers(Chunk* chunk);
		void	scheduleChunkDestroy(Chunk* c);
		void	deleteOldChunks(glm::ivec2 pos, std::unordered_map<glm::ivec2, Chunk *> chunks);
		VkExtent2D getSwapChainExtent() { return this->swapChainExtent; };
		void	vkWait();
};


#endif
