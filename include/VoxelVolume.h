#pragma once
#include <cstddef>
#include <string>
#include <vector>

class VoxelVolume {
public:
  // Carga todas las imagenes .png de la carpeta dada (ordenadas por nombre),
  // cada una es una capa en el eje z. Un pixel != 0 se considera hueso.
  bool loadFromFolder(const std::string &folderPath);

  int width() const { return width_; }
  int height() const { return height_; }
  int depth() const { return depth_; }

  // Cuenta vóxeles activos en el grid; sirve para verificar la carga antes
  // de implementar el culling de superficie.
  size_t countActive() const;

private:
  int width_ = 0, height_ = 0, depth_ = 0;
  std::vector<bool>
      grid_; // 1 bit por voxel (400x512x964 en ~24MB en vez de ~190MB)

  inline size_t index(int x, int y, int z) const {
    return static_cast<size_t>(z) * width_ * height_ +
           static_cast<size_t>(y) * width_ + x;
  }
};
