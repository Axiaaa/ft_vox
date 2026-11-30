#include "World.hpp"
#include "Camera.hpp"
#include "Chunk.hpp"
#include "glm/fwd.hpp"
#include <unistd.h>
#include <vulkan/vulkan_core.h>
#include <VulkanApp.hpp>
#include <map>

std::vector<glm::ivec2> World::getCoordsInSpiralOrder(glm::ivec2 center)
{
    const int side  = 2 * _renderDistance + 1;
    const int total = side * side;
    std::map<int, std::vector<glm::ivec2>> coords;

    for (int i = 0; i <= _renderDistance; i++)
    for (int j = 0; j <= _renderDistance; j++)
    {
		int distance = i*i + j*j;
		coords[distance].push_back(glm::ivec2(center.x + i, center.y + j));
		if (j) 
			coords[distance].push_back(glm::ivec2(center.x + i, center.y - j));
		if (i) 
			coords[distance].push_back(glm::ivec2(center.x - i, center.y + j));
		if (i && j) 
			coords[distance].push_back(glm::ivec2(center.x - i, center.y - j));
	}
	std::vector<glm::ivec2> final(total);
	for (auto [d, coord_vec]: coords)
		for (auto coord: coord_vec)
			final.push_back(coord);
	return final;
}

std::vector<Chunk*> World::updateVisibleChunks(glm::ivec2 center, VulkanApp* vkApp)
{
    std::vector<Chunk*> done;
    {
        std::lock_guard<std::mutex> lock(_genChunksMutex);
        std::swap(done, _ready);
        for (Chunk* c : done)
            _chunkInProgress.erase(c->coords);
    }
    for (auto it = done.begin(); it != done.end(); ) {
        if (is_in_render_box((*it)->coords, center)) {
            _chunks[(*it)->coords] = *it;
             vkApp->vkCreateChunkBuffers(*it);
            ++it;
        } else {
            delete *it;
            it = done.erase(it);   // it now points to the next element
        }
    }

    auto coords = getCoordsInSpiralOrder(center);
    for (auto coord: coords)
    {   
        if (!is_in_render_box(coord, center)){ continue; };
        if (_chunks.find(coord) != _chunks.end()) continue;
        bool claimed;
        {
            std::lock_guard<std::mutex> lock(_genChunksMutex);
            claimed = _chunkInProgress.insert(coord).second;
        }
        if (claimed)
            _chunkGenThreadPool.enqueue([this, coord, vkApp] {
                Chunk* c = new Chunk(coord);
                c->meshing();
                std::lock_guard<std::mutex> lock(_genChunksMutex);
                _ready.push_back(c);
            });
    }
    return done;
}


glm::vec2 World::get_relative_position(glm::vec3 camera_pos) {
  glm::vec2 relative_pos(
      {(int)(camera_pos.x / CHUNK_SIZE), (int)(camera_pos.z / CHUNK_SIZE)});

  if (camera_pos.x < 0)
    relative_pos.x--;
  if (camera_pos.z < 0)
    relative_pos.y--;
  return (relative_pos);
}

int World::is_in_render_box(glm::vec2 coord,
                            glm::vec2 cam_pos_relative_to_chunks) {
  return (distance2(coord, cam_pos_relative_to_chunks) <=
          _renderDistance * _renderDistance);
}

int World::distance2(glm::vec2 a, glm::vec2 b) {
  glm::vec2 dir = a - b;

  return (dir.x * dir.x + dir.y * dir.y);
}

void World::removeChunk(Chunk *c) {
  _chunks.erase(c->coords);
  delete c;
};

void World::addChunk(Chunk *c) { _chunks[c->coords] = c; }

Chunk *World::getChunk(glm::ivec2 coords) const {
  auto it = _chunks.find(coords);
  if (it != _chunks.end())
    return it->second;
  throw std::runtime_error(
      "The chunk you ask to get isn't in World::_chunk ! ");
};


const std::vector<Chunk*>& World::getAllVisibleChunks(Camera* camera, VkExtent2D extent)
{
    // Frustum frustum = camera->frustumFromMatrix(extent);
    _visibleChunks.clear();

    for (auto& [coord, chunk] : _chunks)
        // if (chunk->aabb.isOnFrustum(frustum))
            _visibleChunks.push_back(chunk);

    return _visibleChunks;
}


void World::unrenderChunks(VulkanApp *vkapp, glm::vec2 relative_pos)
{
    std::vector<Chunk*> toRemove;
    for (auto [coords, chunk] : this->_chunks)
        if (!is_in_render_box(coords, relative_pos))
            toRemove.push_back(chunk);
    for (auto c : toRemove)
    {
        _chunkGenThreadPool.enqueue([this, vkapp, c] {
            vkapp->scheduleChunkDestroy(c);
            removeChunk(c);
        });
    }
}

void World::updateRenderDistance(int r, VulkanApp* vkApp, glm::vec2 relative_pos)
{
    _chunkGenThreadPool.restart();
    for (Chunk* c : _ready)
        delete c;
    _ready.clear();
    _chunkInProgress.clear();
    std::vector<Chunk*> toRemove;
    for (auto [coords, chunk] : _chunks)
    {
        if (!is_in_render_box(coords, relative_pos))
            toRemove.push_back(chunk);
    }
    for (auto c : toRemove) {
        vkApp->scheduleChunkDestroy(c);
        removeChunk(c);
    }
    _renderDistance = r;
}

World::~World()
{
    _chunkGenThreadPool.stop();
    for (Chunk* c : _ready)
        delete c;
    _ready.clear();
    for (auto& [coords, chunk] : _chunks) 
        delete chunk;
    _chunks.clear();
}