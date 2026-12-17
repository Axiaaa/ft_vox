#include "Noise.hpp"
#include "random"
#include "cmath"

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
Noise::~Noise() {}

int Noise::hash(int x) const { return permutationTable[x]; }
int Noise::hash(const int &x, const int &y, const int &z) const  { return permutationTable[permutationTable[permutationTable[x] + y] + z]; }
int Noise::hash(int x, int y) const { return permutationTable[permutationTable[x] + y]; }
float Noise::lerp(float t, float a, float b) { return a + t * (b - a); }
float Noise::fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }

float Noise::grad(int32_t hash, float x, float y, float z) {
	int h = hash & 15;
	float u = h < 8 ? x : y;
	float v = h < 4 ? y : h == 12 || h == 14 ? x : z;
	return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
}

float Noise::grad(int32_t hash, float x, float y) {
	const int32_t h = hash & 0x3F;
	const float u = h < 4 ? x : y;
	const float v = h < 4 ? y : x;
	return ((h & 1) ? -u : u) + ((h & 2) ? -2.0f * v : 2.0f * v);
}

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

float Noise::Simplex3D(glm::vec3 coords)
{
	float x = coords.x;
	float y = coords.y;
	float z = coords.z;
	float n0, n1, n2, n3;

	static const float F3 = 1.0f / 3.0f;
	static const float G3 = 1.0f / 6.0f;

	float s = (x + y + z) * F3;
	int i = floorf(x + s);
	int j = floorf(y + s);
	int k = floorf(z + s);
	float t = (i + j + k) * G3;
	float X0 = i - t;
	float Y0 = j - t;
	float Z0 = k - t;
	float x0 = x - X0;
	float y0 = y - Y0;
	float z0 = z - Z0;

	int i1, j1, k1;
	int i2, j2, k2;
	if (x0 >= y0) {
		if (y0 >= z0) {
			i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 1; k2 = 0;
		} else if (x0 >= z0) {
			i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 0; k2 = 1;
		} else {
			i1 = 0; j1 = 0; k1 = 1; i2 = 1; j2 = 0; k2 = 1;
		}
	} else {
		if (y0 < z0) {
			i1 = 0; j1 = 0; k1 = 1; i2 = 0; j2 = 1; k2 = 1;
		} else if (x0 < z0) {
			i1 = 0; j1 = 1; k1 = 0; i2 = 0; j2 = 1; k2 = 1;
		} else {
			i1 = 0; j1 = 1; k1 = 0; i2 = 1; j2 = 1; k2 = 0;
		}
	}

	float x1 = x0 - i1 + G3;
	float y1 = y0 - j1 + G3;
	float z1 = z0 - k1 + G3;
	float x2 = x0 - i2 + 2.0f * G3;
	float y2 = y0 - j2 + 2.0f * G3;
	float z2 = z0 - k2 + 2.0f * G3;
	float x3 = x0 - 1.0f + 3.0f * G3;
	float y3 = y0 - 1.0f + 3.0f * G3;
	float z3 = z0 - 1.0f + 3.0f * G3;
	
	const int ii = i & tableSizeMask;
	const int jj = j & tableSizeMask;
	const int kk = k & tableSizeMask;

	int gi0 = hash(ii + hash(jj + hash(kk)));
	int gi1 = hash(ii + i1 + hash(jj + j1 + hash(kk + k1)));
	int gi2 = hash(ii + i2 + hash(jj + j2 + hash(kk + k2)));
	int gi3 = hash(ii + 1 + hash(jj + 1 + hash(kk + 1)));

	float t0 = 0.6f - x0*x0 - y0*y0 - z0*z0;
	if (t0 < 0) {
		n0 = 0.0;
	} else {
		t0 *= t0;
		n0 = t0 * t0 * grad(gi0, x0, y0, z0);
	}
	float t1 = 0.6f - x1*x1 - y1*y1 - z1*z1;
	if (t1 < 0) {
		n1 = 0.0;
	} else {
		t1 *= t1;
		n1 = t1 * t1 * grad(gi1, x1, y1, z1);
	}
	float t2 = 0.6f - x2*x2 - y2*y2 - z2*z2;
	if (t2 < 0) {
		n2 = 0.0;
	} else {
		t2 *= t2;
		n2 = t2 * t2 * grad(gi2, x2, y2, z2);
	}
	float t3 = 0.6f - x3*x3 - y3*y3 - z3*z3;
	if (t3 < 0) {
		n3 = 0.0;
	} else {
		t3 *= t3;
		n3 = t3 * t3 * grad(gi3, x3, y3, z3);
	}
	return 32.0f*(n0 + n1 + n2 + n3);
}