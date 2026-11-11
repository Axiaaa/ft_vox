#include "World.hpp"
#include "Chunk.hpp"

std::vector<Chunk*> World::updateVisibleChunks(glm::ivec2 center)
{
    std::vector<Chunk*> done;
    {
        std::lock_guard<std::mutex> lock(_chunksMutex);
        std::swap(done, _ready);
        for (Chunk* c : done)
            _chunkInProgress.erase(c->coords);
    }
    for (Chunk* c : done)
        _chunks[c->coords] = c;

    for (int y = center.y - RENDER_DISTANCE; y <= center.y + RENDER_DISTANCE; y++)
    	for (int x = center.x - RENDER_DISTANCE; x <= center.x + RENDER_DISTANCE; x++)
        {
            glm::ivec2 coord(x, y);
            if (!is_in_render_box(coord, center)) continue;
            if (_chunks.find(coord) != _chunks.end()) continue;

            bool claimed;
            {
                std::lock_guard<std::mutex> lock(_chunksMutex);
                claimed = _chunkInProgress.insert(coord).second;
            }
            if (claimed)
                _chunkGenThreadPool.enqueue([this, coord] {
                    Chunk* c = new Chunk(coord);
                    std::lock_guard<std::mutex> lock(_chunksMutex);
                    _ready.push_back(c);
                });
        }
    return done;
}
