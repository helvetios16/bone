#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <string>
#include <vector>

// Un voxel activo (hueso). Guarda su posicion discreta en el volumen y,
// opcionalmente, informacion adicional para mejorar la visualizacion.
struct Voxel {
  int x, y, z;
  uint8_t value; // 1 = hueso
};

// Instancia enviada a la GPU: solo lo minimo por voxel (posicion en espacio
// de mundo, ya centrada y escalada). Mantiene el buffer de instancias liviano
// para volumenes de varios millones de voxeles.
struct VoxelInstance {
  glm::vec3 position;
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

  // Lista de voxeles activos que tienen al menos una cara expuesta al aire
  // (o al borde del volumen). Evita instanciar voxeles totalmente internos,
  // que nunca serian visibles, reduciendo drasticamente el numero de cubos.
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
