#include "World.hpp"
#include "Camera.hpp"
#include "Chunk.hpp"
#include "glm/fwd.hpp"
#include <vulkan/vulkan_core.h>

std::vector<glm::ivec2> World::getCoordsInSpiralOrder(glm::ivec2 center)
{
    const int side  = 2 * RENDER_DISTANCE + 1;
    const int total = side * side;

    std::vector<glm::ivec2> coords;
    coords.reserve(total);

    int x = 0, y = 0;
    int dx = 0, dy = -1;

    for (int i = 0; i < total; ++i)
    {
        coords.emplace_back(center.x + x, center.y + y);
        if (x == y || (x < 0 && x == -y) || (x > 0 && x == 1 - y))
        {
            int tmp = dx;
            dx = -dy;
            dy = tmp;
        }
        x += dx;
        y += dy;
    }
    return coords;
}

std::vector<Chunk*> World::updateVisibleChunks(glm::ivec2 center)
{
    std::vector<Chunk*> done;
    {
        std::lock_guard<std::mutex> lock(_chunksMutex);
        std::swap(done, _ready);
        for (Chunk* c : done)
            _chunkInProgress.erase(c->coords);
    }
    for (auto it = done.begin(); it != done.end(); ) {
        if (is_in_render_box((*it)->coords, center)) {
            _chunks[(*it)->coords] = *it;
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
                std::lock_guard<std::mutex> lock(_chunksMutex);
                claimed = _chunkInProgress.insert(coord).second;
            }
            if (claimed)
                _chunkGenThreadPool.enqueue([this, coord] {
                    Chunk* c = new Chunk(coord);
                    c->greedyMeshing();
                    std::lock_guard<std::mutex> lock(_chunksMutex);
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
          RENDER_DISTANCE * RENDER_DISTANCE);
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
    Frustum frustum = camera->frustumFromMatrix(extent);
    _visibleChunks.clear();

    for (auto& [coord, chunk] : _chunks)
        if (chunk->aabb.isOnFrustum(frustum))
            _visibleChunks.push_back(chunk);

    return _visibleChunks;
}
