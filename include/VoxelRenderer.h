#pragma once
#include "VoxelVolume.h"
#include <glm/glm.hpp>
#include <vector>

// Renderiza una malla de superficie de los voxeles (caras expuestas) con
// suavizado laplaciano aplicado a los vertices.
class VoxelRenderer {
public:
  VoxelRenderer(const VoxelVolume &volume);
  ~VoxelRenderer();

  void draw() const;
  size_t getIndexCount() const { return indexCount_; }

private:
  unsigned int vao_ = 0, vbo_ = 0, ebo_ = 0;
  size_t indexCount_ = 0;
};
