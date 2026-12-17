#include "Noise.hpp"

extern unsigned long long seed;

Noise::Noise() 
{ 
	std::mt19937 generator(seed); 
	std::uniform_int_distribution<unsigned> distributionInt; 
	auto diceInt = std::bind(distributionInt, generator); 

	for (unsigned i = 0; i < tableSize; ++i) 
		permutationTable[i] = i; 

	for (unsigned i = 0; i < tableSize; ++i) 
		std::swap(permutationTable[i], permutationTable[diceInt() & tableSizeMask]); 

	for (unsigned i = 0; i < tableSize; ++i) 
		permutationTable[tableSize + i] = permutationTable[i]; 
}

int Noise::hash(const int &x, const int &y, const int &z) const  { return permutationTable[permutationTable[permutationTable[x] + y] + z]; }
int Noise::hash(int x, int y) const { return permutationTable[permutationTable[x] + y]; }
float Noise::lerp(float t, float a, float b) { return a + t * (b - a); }
float Noise::fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }
float Noise::grad(int hash, float x, float y) { return ((hash & 1) == 0 ? x : -x) + ((hash & 2) == 0 ? y : -y); }
float Noise::grad(int hash, glm::vec3 p) {
	int h = hash & 15; 
	float u = h < 8 ? p.x : p.y; 
	float v = h < 4 ? p.y : (h == 12 || h == 14 ? p.x : p.z); 
	return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v); 
}

float Noise::Noise3D(glm::vec3 coords)
{
	// & 255 = % 256 -> 01001001 11010101 & 11111111 = 00000000 11010101 -> in range 0-255
	int xi0 = ((int)std::floor(coords.x)) & tableSizeMask; 
	int yi0 = ((int)std::floor(coords.y)) & tableSizeMask; 
	int zi0 = ((int)std::floor(coords.z)) & tableSizeMask; 

	int xi1 = (xi0 + 1) & tableSizeMask; 
	int yi1 = (yi0 + 1) & tableSizeMask; 
	int zi1 = (zi0 + 1) & tableSizeMask; 

	float tx = coords.x - ((int)std::floor(coords.x));
	float ty = coords.y - ((int)std::floor(coords.y)); 
	float tz = coords.z - ((int)std::floor(coords.z)); 

	// fade function to smooth the interpolation
	float u = fade(tx); 
	float v = fade(ty); 
	float w = fade(tz); 

	float x0 = tx, x1 = tx - 1; 
	float y0 = ty, y1 = ty - 1; 
	float z0 = tz, z1 = tz - 1; 

	// gradients (arrow points on pseudo random direction)
	glm::vec3 p000 = glm::vec3(x0, y0, z0); 
	glm::vec3 p100 = glm::vec3(x1, y0, z0); 
	glm::vec3 p010 = glm::vec3(x0, y1, z0); 
	glm::vec3 p110 = glm::vec3(x1, y1, z0); 

	glm::vec3 p001 = glm::vec3(x0, y0, z1); 
	glm::vec3 p101 = glm::vec3(x1, y0, z1); 
	glm::vec3 p011 = glm::vec3(x0, y1, z1); 
	glm::vec3 p111 = glm::vec3(x1, y1, z1); 

	//we then interpolate everything to find a single point
	return (
		lerp(w,
			lerp(v,
				lerp(u, grad(hash(xi0, yi0, zi0), p000), grad(hash(xi1, yi0, zi0), p100)),
				lerp(u, grad(hash(xi0, yi1, zi0), p010), grad(hash(xi1, yi1, zi0), p110))
			),
			lerp(v,
				lerp(u, grad(hash(xi0, yi0, zi1), p001), grad(hash(xi1, yi0, zi1), p101)),
				lerp(u, grad(hash(xi0, yi1, zi1), p011), grad(hash(xi1, yi1, zi1), p111))
			)
		)
	);
}


float Noise::Noise2D(glm::vec2 coords)
{
	int fx = (int)std::floor(coords.x);
	int fy = (int)std::floor(coords.y);

	int xi0 = fx & tableSizeMask;
	int yi0 = fy & tableSizeMask;
	int xi1 = (xi0 + 1) & tableSizeMask;
	int yi1 = (yi0 + 1) & tableSizeMask;

	float tx = coords.x - fx;
	float ty = coords.y - fy;

	float u = fade(tx);
	float v = fade(ty);

	float n00 = grad(hash(xi0, yi0), tx,     ty);
	float n10 = grad(hash(xi1, yi0), tx - 1, ty);
	float n01 = grad(hash(xi0, yi1), tx,     ty - 1);
	float n11 = grad(hash(xi1, yi1), tx - 1, ty - 1);

	float bottom = lerp(u, n00, n10);
	float top    = lerp(u, n01, n11);
	return lerp(v, bottom, top);
}