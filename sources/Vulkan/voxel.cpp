#include "ft_vox.hpp"
#include "Voxel.hpp"

// void	VulkanApp::loadVoxels()
// {
// 	Chunk chunk;

// 	chunk.loadVoxels();
	// std::unordered_map<Vertex, uint32_t> uniqueVertices{};
	// srand(time(NULL));

	// size_t count = 0;
	// for (int x = 0; x < 32; x++)
	// {
	// 	for (int z = 0; z < 32; z++)
	// 	{
	// 		for (int y = 0; y > -(random() % 3 + 1); y--)
	// 		{
	// 			loadVoxel({x, y, z}, uniqueVertices);
	// 			count++;
	// 		}
	// 	}
	// }
	// std::cout << "Vertices: " << count * 36 << " Blocks:" << count << std::endl;
// }

// void	VulkanApp::loadVoxel(glm::vec3 pos, std::unordered_map<Vertex, uint32_t>& uniqueVertices)
// {
// 	Voxel voxel(pos);

// 	for (auto v : voxel.getVertices())
// 	{
// 		if (uniqueVertices.count(v) == 0) {
// 			uniqueVertices[v] = static_cast<uint32_t>(this->vertices.size());
// 			this->vertices.push_back(v);
// 		}
// 		this->indices.push_back(uniqueVertices[v]);
// 	}
// }
