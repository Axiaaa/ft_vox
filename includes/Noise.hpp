#include "glm_inc.hpp"
#include <cmath>


class Noise {
	private: 
		static const unsigned tableSize = 256; 
		static const unsigned tableSizeMask = tableSize - 1; 
		unsigned permutationTable[tableSize * 2]; 

	public:
		Noise();
		~Noise();
		int hash(const int &x, const int &y, const int &z) const;
		float fade(float t);
		float lerp(float t, float a, float b);
		float grad(int hash, glm::vec3 p);
		int hash(int x, int y) const;
		float grad(int hash, float x, float y);
		float Noise3D(glm::vec3 coords);
		float Noise2D(glm::vec2 coords);
};