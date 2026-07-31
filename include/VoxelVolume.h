#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <string>
#include <vector>

// Un voxel activo (hueso): su posicion discreta en el volumen y su valor
// (1 = hueso; solo se almacenan voxeles activos, el aire nunca se guarda).
struct Voxel {
  int x, y, z;
  uint8_t value;
};

class VoxelVolume {
public:
  // Carga todas las imagenes .png de la carpeta dada (ordenadas por nombre),
  // cada una es una capa en el eje z. Un pixel != 0 se considera hueso.
  bool loadFromFolder(const std::string &folderPath);

  int width() const { return width_; }
  int height() const { return height_; }
  int depth() const { return depth_; }

  bool isActive(int x, int y, int z) const;

  // Lista de voxeles activos con al menos una cara expuesta al aire (o al
  // borde del volumen). Solo estos aportan geometria a la malla de superficie;
  // los voxeles totalmente internos nunca serian visibles y se omiten.
  const std::vector<Voxel> &surfaceVoxels() const { return surfaceVoxels_; }

  // Centro del volumen en coordenadas de voxel, util para centrar la camara.
  glm::vec3 centerVoxel() const;

private:
  int width_ = 0, height_ = 0, depth_ = 0;
  std::vector<bool>
      grid_; // 1 bit por voxel (400x512x964 en ~24MB en vez de ~190MB)
  std::vector<Voxel> surfaceVoxels_;

  inline size_t index(int x, int y, int z) const {
    return static_cast<size_t>(z) * width_ * height_ +
           static_cast<size_t>(y) * width_ + x;
  }

  void buildSurfaceList();
};
