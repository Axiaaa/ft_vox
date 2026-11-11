# ifndef WORLD_HPP
# define WORLD_HPP

# include <unordered_map>
# include <stdexcept>
# include <deque>
# include "ChunkGenThreadPool.hpp"
# include "Chunk.hpp"
# include "glm/fwd.hpp"

# define RENDER_DISTANCE 10

class World {

	private:
		std::mutex                        		_readyMutex;
		std::unordered_map<glm::ivec2, Chunk*>	_chunks;
		ChunkGenThreadPool						_chunkGenThreadPool;

	public:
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
		};

		std::unordered_map<glm::ivec2, Chunk*>& getAllChunks(void) { return this->_chunks; };
		std::unordered_map<glm::ivec2, Chunk*> getAllVisibleChunks(void) const { return this->_chunks; }; //TODO ADD LOGIC

		std::deque<Chunk*> updateVisibleChunks(glm::ivec2 relative_pos)
		{
			glm::vec2								coord_max;
			glm::vec2								coord_min;
			glm::vec2								coord;
			std::deque<Chunk*>						new_chucks;

			coord_min = {relative_pos.x - RENDER_DISTANCE, 	\
						relative_pos.y - RENDER_DISTANCE};
			coord_max = {relative_pos.x + RENDER_DISTANCE, 	\
						relative_pos.y + RENDER_DISTANCE};
			for (int y = coord_min.y; y <= coord_max.y; y++)
				for (int x = coord_min.x; x <= coord_max.x; x++)
				{
					coord = {x, y};
					if (is_in_render_box(coord, relative_pos))
					{
						if (!_chunks[coord]) {
							this->_chunkGenThreadPool.enqueue({ new_chucks.push_back(new Chunk(coord)) });
						}
					}
				}
			return new_chucks;
		}

	  // for (int i = 0; i < 5; ++i) {
	  //       pool.enqueue([i] {
	  //           cout << "Task " << i << " is running on thread "
	  //                << this_thread::get_id() << endl;
	  //           this_thread::sleep_for(
	  //               chrono::milliseconds(100));
	  //       });
	  //   }

		static glm::vec2		get_relative_position(glm::vec3 camera_pos)
		{
			glm::vec2	relative_pos({(int)(camera_pos.x / CHUNK_SIZE), (int)(camera_pos.z / CHUNK_SIZE)});

			if (camera_pos.x < 0)
				relative_pos.x--;
			if (camera_pos.z < 0)
				relative_pos.y--;
			return (relative_pos);
		}

		static unsigned char	is_in_render_box(glm::vec2 coord, 	\
				glm::vec2 cam_pos_relative_to_chunks)
		{
			return (distance2(coord, cam_pos_relative_to_chunks) 	\
					<= RENDER_DISTANCE * RENDER_DISTANCE);
		}

		static unsigned char	distance2(glm::vec2 a, glm::vec2 b)
		{
			glm::vec2	dir = a - b;

			return (dir.x * dir.x + dir.y * dir.y);
		}

};

# endif
