#pragma once
#include <vector>
#include <glm/glm.hpp>

class VoxelVolume;

struct SmoothVertex {
    glm::vec3 position;
    glm::vec3 normal;
};

class SmoothMeshGenerator {
public:
    static void generate(const VoxelVolume& volume, 
                         std::vector<SmoothVertex>& outVertices, 
                         std::vector<unsigned int>& outIndices,
                         int smoothingIterations = 3);
};
