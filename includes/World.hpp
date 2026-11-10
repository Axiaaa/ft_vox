# ifndef WORLD_HPP
# define WORLD_HPP

# include <unordered_map>
# include <stdexcept>

# include "Chunk.hpp"

class World {

	private:
		std::unordered_map<glm::ivec2, Chunk*> _chunks;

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
		
		std::unordered_map<glm::ivec2, Chunk*> getAllChunks(void) const { return this->_chunks; };
		std::unordered_map<glm::ivec2, Chunk*> getAllVisibleChunks(void) const { return this->_chunks; }; //TODO ADD LOGIC 
};

# endif
 