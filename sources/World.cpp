#include "World.hpp"
#include "Camera.hpp"
#include "Chunk.hpp"
#include "glm/fwd.hpp"
#include "ft_vox.hpp"
#include <vulkan/vulkan_core.h>
#include <VulkanApp.hpp>
#include <random>
#include <map>

extern unsigned long long int seed;

std::vector<glm::ivec2> World::getCoordsInCircleOrder(glm::ivec2 center)
{
	const int renderDistanceSquared = _renderDistance * _renderDistance;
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
	std::vector<glm::ivec2> final;
	for (auto [d, coord_vec]: coords)
	{
		if (d > renderDistanceSquared)
			break;
		for (auto coord: coord_vec)
			final.push_back(coord);
	}
	return final;
}

glm::vec2 get_seed_offsets()
{
	std::mt19937_64 rng(seed);
	std::uniform_real_distribution<float> dist(0.0f, 10000.0f);

	return (glm::vec2(dist(rng), dist(rng)));
}

World::World(): _chunkGenThreadPool(), _renderDistance(RENDER_DISTANCE) {
	_seed_offsets = get_seed_offsets();
	_extended_size = CHUNK_SIZE + TRANSITION_DISTANCE;
	_caveNoise1 = FastNoiseLite(seed);
	_caveNoise1.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
	_caveNoise1.SetFrequency(0.02f);
	_caveNoise2 = FastNoiseLite(seed + 1);
	_caveNoise2.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
	_caveNoise2.SetFrequency(0.02f);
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
		} else if (!World::is_in_squared_render_box((*it)->coords, center, _renderDistance + CACHE_SIZE)) {
			_cache[(*it)->coords] = *it;
			vkApp->vkCreateChunkBuffers(*it);
			it = done.erase(it);
		} else {
			delete *it;
			it = done.erase(it);
		}
	}
	auto coords = getCoordsInCircleOrder(center);
	for (auto coord: coords)
	{
		if (_chunks.find(coord) != _chunks.end()) continue;
		if (_chunkInProgress.find(coord) != _chunkInProgress.end()) continue;
		if (_cache.find(coord) != _cache.end()) {
			_chunks[coord] = _cache[coord];
			_cache.erase(coord);
			continue;
		}
		bool claimed;
		{
			std::lock_guard<std::mutex> lock(_genChunksMutex);
			claimed = _chunkInProgress.insert(coord).second;
		}
		if (claimed)
			_chunkGenThreadPool.enqueue([this, coord, vkApp, center] {
				Chunk* c = new Chunk(coord, _extended_size, _seed_offsets, _caveNoise1, _caveNoise2);
				if (World::is_in_render_box(center, c->coords)) {
					c->greedyMeshing();
					std::lock_guard<std::mutex> lock(_genChunksMutex);
					_ready.push_back(c);
				} else {
					delete c;
					std::lock_guard<std::mutex> lock(_genChunksMutex);
					_chunkInProgress.erase(coord);
				}
				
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
  return nullptr;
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

void World::updateRenderDistance(int r, VulkanApp* vkApp, glm::vec2 relative_pos)
{
	_chunkGenThreadPool.restart();
	for (Chunk* c : _ready)
		delete c;
	_ready.clear();
	_chunkInProgress.clear();
	_cache.clear();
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
	for (auto& [coords, chunk] : _cache) 
		delete chunk;
	_cache.clear();
}

bool World::is_in_squared_render_box(glm::vec2 coord, glm::vec2 cam_pos_relative_to_chunks, int render_distance) {
  return (World::distance2(coord, cam_pos_relative_to_chunks) <=
		  render_distance * render_distance);
}

void World::updateCache(VulkanApp *vkApp, glm::vec2 relative_pos)
{
	std::vector<Chunk*> toRemove;
	for (auto [coords, chunk] : _cache)
	{	
		if (!is_in_squared_render_box(coords, relative_pos, _renderDistance + CACHE_SIZE))
			toRemove.push_back(chunk);
	}
	for (auto c : toRemove) {
		vkApp->scheduleChunkDestroy(c);
		_cache.erase(c->coords);
		delete c;
	}
}

const std::string World::getBiomeName(float x, float z)
{
	t_biome_characteristics biome = calculate_biome(glm::vec2(x, z), get_seed_offsets());

	return (BIOME_NAMES.at(biome.biome));
}
