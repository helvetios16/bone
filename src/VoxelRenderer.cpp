#include "VoxelRenderer.h"
#include "CubeMesh.h"
#include "GLPlatform.h"

VoxelRenderer::VoxelRenderer(const std::vector<Voxel> &voxels) {
  glGenVertexArrays(1, &vao_);
  glBindVertexArray(vao_);
  setupCubeMesh();
  setupInstances(voxels);
  glBindVertexArray(0);
}

VoxelRenderer::~VoxelRenderer() {
  glDeleteBuffers(1, &cubeVbo_);
  glDeleteBuffers(1, &cubeEbo_);
  glDeleteBuffers(1, &instanceVbo_);
  glDeleteVertexArrays(1, &vao_);
}

void VoxelRenderer::setupCubeMesh() {
  glGenBuffers(1, &cubeVbo_);
  glBindBuffer(GL_ARRAY_BUFFER, cubeVbo_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(CubeMesh::kVertices),
               CubeMesh::kVertices, GL_STATIC_DRAW);

  glGenBuffers(1, &cubeEbo_);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEbo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(CubeMesh::kIndices),
               CubeMesh::kIndices, GL_STATIC_DRAW);

  const int stride = CubeMesh::kVertexStrideFloats * sizeof(float);
  // aPos
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
  // aNormal
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                        (void *)(3 * sizeof(float)));
}

void VoxelRenderer::setupInstances(const std::vector<Voxel> &voxels) {
  std::vector<glm::vec3> instancePositions;
  instancePositions.reserve(voxels.size());
  for (const auto &v : voxels) {
    instancePositions.emplace_back(static_cast<float>(v.x),
                                   static_cast<float>(v.y),
                                   static_cast<float>(v.z));
  }
  instanceCount_ = instancePositions.size();

  glGenBuffers(1, &instanceVbo_);
  glBindBuffer(GL_ARRAY_BUFFER, instanceVbo_);
  glBufferData(GL_ARRAY_BUFFER, instancePositions.size() * sizeof(glm::vec3),
               instancePositions.data(), GL_STATIC_DRAW);

  // aInstancePos (location 2), un vec3 por instancia
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void *)0);
  glVertexAttribDivisor(2, 1);
}

void VoxelRenderer::draw() const {
  glBindVertexArray(vao_);
  glDrawElementsInstanced(GL_TRIANGLES, CubeMesh::kIndexCount, GL_UNSIGNED_INT,
                          0, static_cast<GLsizei>(instanceCount_));
  glBindVertexArray(0);
}
