#include "VoxelRenderer.h"
#include "SmoothMeshGenerator.h"
#include "GLPlatform.h"
#include <iostream>

VoxelRenderer::VoxelRenderer(const VoxelVolume &volume) {
  std::vector<SmoothVertex> vertices;
  std::vector<unsigned int> indices;

  // Generate the smooth mesh from the volume
  std::cout << "Generando malla suavizada..." << std::endl;
  SmoothMeshGenerator::generate(volume, vertices, indices, 3 /* iterations */);
  std::cout << "Malla final generada con " << vertices.size() << " vertices y " << (indices.size()/3) << " triangulos." << std::endl;

  indexCount_ = indices.size();

  glGenVertexArrays(1, &vao_);
  glBindVertexArray(vao_);

  glGenBuffers(1, &vbo_);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(SmoothVertex), vertices.data(), GL_STATIC_DRAW);

  glGenBuffers(1, &ebo_);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  // aPos (location 0)
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SmoothVertex), (void*)offsetof(SmoothVertex, position));
  
  // aNormal (location 1)
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(SmoothVertex), (void*)offsetof(SmoothVertex, normal));

  glBindVertexArray(0);
}

VoxelRenderer::~VoxelRenderer() {
  glDeleteBuffers(1, &vbo_);
  glDeleteBuffers(1, &ebo_);
  glDeleteVertexArrays(1, &vao_);
}

void VoxelRenderer::draw() const {
  glBindVertexArray(vao_);
  glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount_), GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
