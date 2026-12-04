# ifndef VERTEX_HPP
# define VERTEX_HPP

# include "glm_inc.hpp"
# include <vulkan/vulkan_core.h>

struct FaceConfig
{
    int sliceAxis;
    int widthAxis;
    int heightAxis;
};

static constexpr FaceConfig faceConfigs[6] =
{
    { 2, 0, 1 }, // FRONT  (Z, X, Y)
    { 0, 2, 1 }, // RIGHT  (X, Z, Y)
    { 2, 0, 1 }, // BACK   (Z, X, Y)
    { 0, 2, 1 }, // LEFT   (X, Z, Y)
    { 1, 0, 2 }, // TOP    (Y, X, Z)
    { 1, 0, 2 }  // BOTTOM (Y, X, Z)
};

typedef enum e_faces
{
	FRONT,
	RIGHT,
	BACK,
	LEFT,
	TOP,
	BOTTOM
}	t_faces;

inline const std::vector<std::vector<unsigned char>>	voxelsTextures = {
	{0, 0, 0, 0, 0, 0}, // Air
	{0, 0, 0, 0, 0, 0}, // Dirt
	{1, 1, 1, 1, 0, 0}, // Grass
	{2, 2, 2, 2, 2, 2}, // Basalt
	{3, 3, 3, 3, 3, 3}  // Pumpkin
};

inline const int nb_textures = voxelsTextures.size() - 1;

typedef enum e_voxel_type
{
	AIR,
	VOXEL_DIRT,
	VOXEL_GRASS,
	VOXEL_BASALT,
	VOXEL_PUMPKIN
}	t_voxel_type;

inline const glm::vec3								color({0, 0, 0});
inline const glm::vec3								A({0, 0, 0});
inline const glm::vec3								B({1, 0, 0});
inline const glm::vec3								C({1, 1, 0});
inline const glm::vec3								D({0, 1, 0});
inline const glm::vec3								E({0, 0, 1});
inline const glm::vec3								F({1, 0, 1});
inline const glm::vec3								G({1, 1, 1});
inline const glm::vec3								H({0, 1, 1});
inline const glm::vec2								T_A({0, 0});
inline const glm::vec2								T_B({1, 0});
inline const glm::vec2								T_C({1, 1});
inline const glm::vec2								T_D({0, 1});

static const glm::vec3 faceCorners[6][4] = {
	{A, B, C, D}, // Front
	{B, F, G, C}, // Right
	{F, E, H, G}, // Back
	{E, A, D, H}, // Left
	{D, C, G, H}, // Top (y = 1)
	{E, F, B, A}, // Bottom (y = 0)
};

static const glm::vec2 faceUVs[4] = {T_A, T_B, T_C, T_D};
static const int quadIdx[6] = {0, 2, 1, 0, 3, 2};

static const int skip[6] = {
	2, // Front
	0, // Right
	2, // Back
	0, // Left
	1, // Top (y = 1)
	1, // Bottom (y = 0)
};

inline const std::vector<glm::vec2> texture_mapping = {T_A, T_C, T_B, T_A, T_D, T_C}; // Texture coordinates for each face


struct	Vertex
{
	glm::vec3	pos;
	glm::vec2	texCoord;
	uint32_t	texIndex;

	static VkVertexInputBindingDescription getBindingDescription() {
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(Vertex);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

		return bindingDescription;
	}

	static std::array<VkVertexInputAttributeDescription, 3> getAttributeDescriptions() {
		std::array<VkVertexInputAttributeDescription, 3> attributeDescriptions{};

		attributeDescriptions[0].binding = 0;
		attributeDescriptions[0].location = 0;
		attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(Vertex, pos);

		// attributeDescriptions[1].binding = 0;
		// attributeDescriptions[1].location = 1;
		// attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		// attributeDescriptions[1].offset = offsetof(Vertex, texCoord);

		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[1].offset = offsetof(Vertex, texCoord);

		attributeDescriptions[2].binding = 0;
		attributeDescriptions[2].location = 2;
		attributeDescriptions[2].format = VK_FORMAT_R32_UINT;
		attributeDescriptions[2].offset = offsetof(Vertex, texIndex);

		return attributeDescriptions;
	}

	bool operator==(const Vertex& other) const {
		return pos == other.pos && texCoord == other.texCoord && texIndex == other.texIndex;
	}
};

namespace std {
	template<> struct hash<Vertex> {
		size_t operator()(const Vertex& v) const {
			size_t h = hash<float>()(v.pos.x);
			h = h * 31 + hash<float>()(v.pos.y);
			h = h * 31 + hash<float>()(v.pos.z);
			h = h * 31 + hash<float>()(v.texCoord.x);
			h = h * 31 + hash<float>()(v.texCoord.y);
			h = h * 31 + hash<uint32_t>()(v.texIndex);
			return h;
		}
	};
}


# endif
