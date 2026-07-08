#pragma once
#include "VoxelVolume.h"
#include <glm/glm.hpp>
#include <vector>

// Dibuja el conjunto de voxeles activos como cubos instanciados: una sola
// malla de cubo unitario reutilizada para todas las instancias, cada una
// desplazada segun la posicion de su voxel (aInstancePos por instancia).
class VoxelRenderer {
public:
  VoxelRenderer(const std::vector<Voxel> &voxels);
  ~VoxelRenderer();

  void draw() const;
  size_t instanceCount() const { return instanceCount_; }

private:
  unsigned int vao_ = 0, cubeVbo_ = 0, cubeEbo_ = 0, instanceVbo_ = 0;
  size_t instanceCount_ = 0;

  void setupCubeMesh();
  void setupInstances(const std::vector<Voxel> &voxels);
};
