# ifndef WORLD_HPP
# define WORLD_HPP

# include <mutex>
# include <unordered_map>
# include <stdexcept>
# include "ChunkGenThreadPool.hpp"
# include "Chunk.hpp"
# include "glm/fwd.hpp"
# include <unordered_set>

# define RENDER_DISTANCE 10

class World {

	private:
		std::mutex                        		_chunksMutex;
		std::vector<Chunk*> 					_ready;
		std::unordered_set<glm::ivec2>			_chunkInProgress;
		std::unordered_map<glm::ivec2, Chunk*>	_chunks; //finished
		ChunkGenThreadPool						_chunkGenThreadPool;

	public:
		World(): _chunkGenThreadPool(ChunkGenThreadPool())
		{}

		std::vector<Chunk*> updateVisibleChunks(glm::ivec2 center);

		Chunk*	getChunk(glm::ivec2 coords) const {
				auto it = _chunks.find(coords);
				if (it != _chunks.end())
					return it->second;
				throw std::runtime_error("The chunk you ask to get isn't in World::_chunk ! ");
		};

		void	addChunk(Chunk* c) {
			_chunks[c->coords] = c;
		};

		void	removeChunk(Chunk* c) {
			_chunks.erase(c->coords);
			delete c;
		};

		std::unordered_map<glm::ivec2, Chunk*>& getAllChunks(void) { return this->_chunks; };
		std::unordered_map<glm::ivec2, Chunk*> getAllVisibleChunks(void) const { return this->_chunks; }; //TODO ADD LOGIC

		static glm::vec2		get_relative_position(glm::vec3 camera_pos)
		{
			glm::vec2	relative_pos({(int)(camera_pos.x / CHUNK_SIZE), (int)(camera_pos.z / CHUNK_SIZE)});

			if (camera_pos.x < 0)
				relative_pos.x--;
			if (camera_pos.z < 0)
				relative_pos.y--;
			return (relative_pos);
		}

		static int	is_in_render_box(glm::vec2 coord, 	\
				glm::vec2 cam_pos_relative_to_chunks)
		{
			return (distance2(coord, cam_pos_relative_to_chunks) 	\
					<= RENDER_DISTANCE * RENDER_DISTANCE);
		}

		static int	distance2(glm::vec2 a, glm::vec2 b)
		{
			glm::vec2	dir = a - b;

			return (dir.x * dir.x + dir.y * dir.y);
		}

};

# endif
