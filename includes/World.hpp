# ifndef WORLD_HPP
# define WORLD_HPP

# include <mutex>
# include <unordered_map>
# include "Camera.hpp"
# include "ChunkGenThreadPool.hpp"
# include "Chunk.hpp"
# include <unordered_set>
# include "FastNoiseLite.h"

class VulkanApp;

class World {

	private:
		std::mutex								_genChunksMutex;
		std::mutex								_deleteChunkMutex;
		std::unordered_map<glm::ivec2, Chunk*>	_cache;
		std::vector<Chunk*>						_ready;
		std::unordered_set<glm::ivec2>			_chunkInProgress;
		std::unordered_map<glm::ivec2, Chunk*>	_chunks; //finished
		std::vector<Chunk*>						_visibleChunks;

		FastNoiseLite								_caveNoise1;
		FastNoiseLite								_caveNoise2;
		glm::vec2									_seed_offsets;
		int											_extended_size;

		int											_renderDistance;
		ChunkGenThreadPool							_chunkGenThreadPool;

	public:
		World();
		~World();

		std::vector<Chunk*> updateVisibleChunks(glm::ivec2 center, VulkanApp* vkApp);
		Chunk *getChunk(glm::ivec2 coords) const;
		void addChunk(Chunk *c);
		void addCachedChunk(Chunk *c) { _chunks.erase(c->coords); _cache[c->coords] = c;  };
		void removeChunk(Chunk *c);
		const std::unordered_map<glm::ivec2, Chunk*>& getCache() { return this->_cache; }
		int getCacheSize() { return this->_cache.size(); }
		void updateCache(VulkanApp *vkApp, glm::vec2 relative_pos);
		void updateRenderDistance(int r, VulkanApp *vkapp, glm::vec2 relative_pos);
		std::unordered_map<glm::ivec2, Chunk*>& getAllChunks(void) { return this->_chunks; };
		const std::vector<Chunk*>& getAllVisibleChunks(Camera* camera, VkExtent2D extent); // TODO ADD LOGIC

		static glm::vec2 get_relative_position(glm::vec3 camera_pos);
		std::vector<glm::ivec2> getCoordsInCircleOrder(glm::ivec2 center);
		int is_in_render_box(glm::vec2 coord, glm::vec2 cam_pos_relative_to_chunks);
		bool is_in_squared_render_box(glm::vec2 coord, glm::vec2 cam_pos_relative_to_chunks, int render_distance);
		static int distance2(glm::vec2 a, glm::vec2 b);
		int getRenderDistance() const { return _renderDistance; }
		static const std::string getBiomeName(float x, float z);
};

# endif
