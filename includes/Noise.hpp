#include "glm_inc.hpp"


class Noise {
	private: 
		static const unsigned tableSize = 256; 
		static const unsigned tableSizeMask = tableSize - 1; 
		unsigned permutationTable[tableSize * 2]; 

	public:
		Noise();
		~Noise();
		float fade(float t);
		float lerp(float t, float a, float b);
		
		int hash(int x) const;
		int hash(int x, int y) const;
		int hash(const int &x, const int &y, const int &z) const;
		
		float grad(int hash, glm::vec3 p);
		float grad(int32_t hash, float x);
		float grad(int hash, float x, float y);
		float grad(int32_t hash, float x, float y, float z);

		float Noise3D(glm::vec3 coords);
		float Noise2D(glm::vec2 coords);
		float Simplex3D(glm::vec3 coords);
};