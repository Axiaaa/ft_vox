#include "ft_vox.hpp"
#include <chrono>
#include "string.h"

void VulkanApp::updateUniformBuffer(uint32_t currentImage, Camera* camera)
{
	static auto startTime = std::chrono::high_resolution_clock::now();

	auto currentTime = std::chrono::high_resolution_clock::now();
	float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

	UniformBufferObject ubo{};

	ubo.model = glm::rotate(glm::mat4(1.0f), 0.f, glm::vec3(0.0f, 1.f, 0.f));
	ubo.view = camera->getViewMatrix();
	ubo.proj = camera->getProjMatrix(swapChainExtent);
	ubo.proj[1][1] *= -1;


	memcpy(uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
}

void VulkanApp::createCommandBuffers()
{
	commandBuffers.resize(MAX_FRAMES_IN_FLIGHT);

	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.commandPool = commandPool;
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandBufferCount = (uint32_t) commandBuffers.size();

	if (vkAllocateCommandBuffers(device, &allocInfo, commandBuffers.data()) != VK_SUCCESS) {
		throw std::runtime_error("failed to allocate command buffers!");
	}
}

void VulkanApp::createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory)
{
	VkBufferCreateInfo bufferInfo{};
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.size = size;
	bufferInfo.usage = usage;
	bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	if (vkCreateBuffer(device, &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
		throw std::runtime_error("failed to create buffer!");
	}

	VkMemoryRequirements memRequirements;
	vkGetBufferMemoryRequirements(device, buffer, &memRequirements);

	VkMemoryAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties);

	if (vkAllocateMemory(device, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
		throw std::runtime_error("failed to allocate buffer memory!");
	}

	vkBindBufferMemory(device, buffer, bufferMemory, 0);
}

void VulkanApp::copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size)
{
	VkCommandBuffer commandBuffer = beginSingleTimeCommands();

	VkBufferCopy copyRegion{};
	copyRegion.size = size;
	vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

	endSingleTimeCommands(commandBuffer);
}

void VulkanApp::createUniformBuffers()
{
	VkDeviceSize bufferSize = sizeof(UniformBufferObject);

	uniformBuffers.resize(MAX_FRAMES_IN_FLIGHT);
	uniformBuffersMemory.resize(MAX_FRAMES_IN_FLIGHT);
	uniformBuffersMapped.resize(MAX_FRAMES_IN_FLIGHT);

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		createBuffer(bufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, uniformBuffers[i], uniformBuffersMemory[i]);

		vkMapMemory(device, uniformBuffersMemory[i], 0, bufferSize, 0, &uniformBuffersMapped[i]);
	}
}

// void VulkanApp::createVertexBuffer() {
// 	VkDeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

// 	VkBuffer stagingBuffer;
// 	VkDeviceMemory stagingBufferMemory;
// 	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

// 	void* data;
// 	vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
// 		memcpy(data, vertices.data(), (size_t) bufferSize);
// 	vkUnmapMemory(device, stagingBufferMemory);

// 	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory);

// 	copyBuffer(stagingBuffer, vertexBuffer, bufferSize);

// 	vkDestroyBuffer(device, stagingBuffer, nullptr);
// 	vkFreeMemory(device, stagingBufferMemory, nullptr);
// }

// void VulkanApp::createIndexBuffer() {
// 	VkDeviceSize bufferSize = sizeof(indices[0]) * indices.size();

// 	VkBuffer stagingBuffer;
// 	VkDeviceMemory stagingBufferMemory;
// 	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

// 	void* data;
// 	vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
// 		memcpy(data, indices.data(), (size_t) bufferSize);
// 	vkUnmapMemory(device, stagingBufferMemory);

// 	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, indexBuffer, indexBufferMemory);

// 	copyBuffer(stagingBuffer, indexBuffer, bufferSize);

// 	vkDestroyBuffer(device, stagingBuffer, nullptr);
// 	vkFreeMemory(device, stagingBufferMemory, nullptr);
// }

void VulkanApp::createFramebuffers() {
	swapChainFramebuffers.resize(swapChainImageViews.size());

	for (size_t i = 0; i < swapChainImageViews.size(); i++) {
		std::array<VkImageView, 3> attachments = {
			colorImageView,
			depthImageView,
			swapChainImageViews[i]
		};

		VkFramebufferCreateInfo framebufferInfo{};
		framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebufferInfo.renderPass = renderPass;
		framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
		framebufferInfo.pAttachments = attachments.data();
		framebufferInfo.width = swapChainExtent.width;
		framebufferInfo.height = swapChainExtent.height;
		framebufferInfo.layers = 1;

		if (vkCreateFramebuffer(device, &framebufferInfo, nullptr, &swapChainFramebuffers[i]) != VK_SUCCESS) {
			throw std::runtime_error("failed to create framebuffer!");
		}
	}
}

void VulkanApp::vkCreateChunkBuffers(Chunk* chunk)
{

	auto chunkVertices = chunk->getVertices();
	auto chunkIndices = chunk->getIndices();
	//std::cout << "Vertices count for chunk " << chunk->coords.x << " " << chunk->coords.y <<  ": " << chunkVertices.size() << std::endl;
	//std::cout << "Indices count for chunk " << chunk->coords.x << " " << chunk->coords.y <<  ": " << chunkIndices.size() << std::endl;
	if (chunkIndices.size() == 0 ||chunkVertices.size()  == 0)
		throw std::runtime_error("vkCreateChunkBuffers: Buffer size is 0 somewhere");

	VkDeviceSize bufferSize = sizeof(chunkVertices[0]) * chunkVertices.size();

	VkBuffer stagingBuffer;
	VkDeviceMemory stagingBufferMemory;
	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

	void* data;
	vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, chunkVertices.data(), (size_t) bufferSize);
	vkUnmapMemory(device, stagingBufferMemory);

	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, chunk->getVkVertexBuffer(), chunk->getVkChunkVertexBufferMemory());

	copyBuffer(stagingBuffer, chunk->getVkVertexBuffer(), bufferSize);

	vkDestroyBuffer(device, stagingBuffer, nullptr);
	vkFreeMemory(device, stagingBufferMemory, nullptr);

	bufferSize = sizeof(chunkIndices[0]) * chunkIndices.size();

	VkBuffer stagingBuffer2;
	VkDeviceMemory stagingBufferMemory2;
	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer2, stagingBufferMemory2);

	void* data2;
	vkMapMemory(device, stagingBufferMemory2, 0, bufferSize, 0, &data2);
		memcpy(data2, chunkIndices.data(), (size_t) bufferSize);
	vkUnmapMemory(device, stagingBufferMemory2);

	createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, chunk->getVkIndicesBuffer(), chunk->getVkChunkIndicesBufferMemory());

	copyBuffer(stagingBuffer2, chunk->getVkIndicesBuffer(), bufferSize);

	vkDestroyBuffer(device, stagingBuffer2, nullptr);
	vkFreeMemory(device, stagingBufferMemory2, nullptr);
}
