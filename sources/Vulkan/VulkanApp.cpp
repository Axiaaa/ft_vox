#include <iostream>

#include "Chunk.hpp"
#include "ft_vox.hpp"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#include "biomes.hpp"

VulkanApp::VulkanApp() {};
VulkanApp::VulkanApp(GLFWwindow *w): window(w), currentFrame(0), physicalDevice(VK_NULL_HANDLE), msaaSamples(VK_SAMPLE_COUNT_1_BIT), _layerCount(TEXTURE_PATHS.size())
{
	createInstance();
	setupDebugMessenger();
	createSurface();
	pickPhysicalDevice();
	createLogicalDevice();
	createSwapChain();
	createImageViews();
	createRenderPass();
	createDescriptorSetLayout();
	createGraphicsPipeline();
	createCommandPool();
	createColorResources();
	createDepthResources();
	createFramebuffers();
	createTextureImage();
	createTextureImageView();
	createTextureSampler();
	createUniformBuffers();
	createDescriptorPool();
	createDescriptorSets();
	createCommandBuffers();
	createSyncObjects();
	createSkyboxImage();
	createSkyboxDescriptors();
	createSkyboxPipeline();
}

void VulkanApp::exitWithError(const std::string& message)
{
	std::cerr << message << std::endl;
	exit(EXIT_FAILURE);
}

VulkanApp::~VulkanApp()
{
	cleanup();
}


void VulkanApp::cleanup()
{
	if (ImGui::GetCurrentContext() != nullptr) {
		ImGui_ImplVulkan_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
	}

	cleanupSwapChain();
	collectDeleteQueue();

	vkDestroyImageView(device, skyboxImageView, nullptr);
	vkDestroyImage(device, skyboxImage, nullptr);
	vkDestroySampler(device, skyboxSampler, nullptr);
	vkDestroyDescriptorSetLayout(device, skyboxDescriptorSetLayout, nullptr);
	vkDestroyPipeline(device, skyboxPipeline, nullptr);
	vkDestroyPipelineLayout(device, skyboxPipelineLayout, nullptr);
	vkFreeMemory(device, skyboxImageMemory, nullptr);

	vkDestroyPipeline(device, graphicsPipeline, nullptr);
	vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
	vkDestroyRenderPass(device, renderPass, nullptr);

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		vkDestroyBuffer(device, uniformBuffers[i], nullptr);
		vkFreeMemory(device, uniformBuffersMemory[i], nullptr);
	}

	vkDestroyDescriptorPool(device, descriptorPool, nullptr);

	vkDestroySampler(device, textureSampler, nullptr);
	vkDestroyImageView(device, textureImageView, nullptr);

	vkDestroyImage(device, textureImage, nullptr);
	vkFreeMemory(device, textureImageMemory, nullptr);

	vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		vkDestroySemaphore(device, imageAvailableSemaphores[i], nullptr);
		vkDestroyFence(device, inFlightFences[i], nullptr);
	}

	for (size_t i = 0; i < renderFinishedSemaphores.size(); i++)
		vkDestroySemaphore(device, renderFinishedSemaphores[i], nullptr);

	vkDestroyCommandPool(device, commandPool, nullptr);

	vkDestroyDevice(device, nullptr);

	if (enableValidationLayers) {
		DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
	}

	vkDestroySurfaceKHR(instance, surface, nullptr);
	vkDestroyInstance(instance, nullptr);
}

void	VulkanApp::freeVkWorld(World *world)
{
	for (auto it : world->getAllChunks())
	{
		vkDestroyBuffer(device, it.second->getVkVertexBuffer(), nullptr);
		vkFreeMemory(device, it.second->getVkChunkVertexBufferMemory(), nullptr);

		vkDestroyBuffer(device, it.second->getVkIndicesBuffer(), nullptr);
		vkFreeMemory(device, it.second->getVkChunkIndicesBufferMemory(), nullptr);
	}
	for (auto it : world->getCache())
	{
		vkDestroyBuffer(device, it.second->getVkVertexBuffer(), nullptr);
		vkFreeMemory(device, it.second->getVkChunkVertexBufferMemory(), nullptr);

		vkDestroyBuffer(device, it.second->getVkIndicesBuffer(), nullptr);
		vkFreeMemory(device, it.second->getVkChunkIndicesBufferMemory(), nullptr);
	}
}

void VulkanApp::scheduleChunkDestroy(Chunk* c) {
    deleteQueue.push_back({c->getVkVertexBuffer(), c->getVkIndicesBuffer(),
                         c->getVkChunkVertexBufferMemory(), c->getVkChunkIndicesBufferMemory(),
                         MAX_FRAMES_IN_FLIGHT + 1});
    c->releaseVkHandles();
}
