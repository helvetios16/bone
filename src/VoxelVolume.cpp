#include "VoxelVolume.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

bool VoxelVolume::isActive(int x, int y, int z) const {
  if (x < 0 || y < 0 || z < 0 || x >= width_ || y >= height_ || z >= depth_)
    return false;
  return grid_[index(x, y, z)];
}

glm::vec3 VoxelVolume::centerVoxel() const {
  return glm::vec3(width_ * 0.5f, height_ * 0.5f, depth_ * 0.5f);
}

bool VoxelVolume::loadFromFolder(const std::string &folderPath) {
  std::vector<fs::path> files;
  for (const auto &entry : fs::directory_iterator(folderPath)) {
    if (entry.is_regular_file() && entry.path().extension() == ".png") {
      files.push_back(entry.path());
    }
  }
  if (files.empty()) {
    std::cerr << "No se encontraron imagenes .png en: " << folderPath
              << std::endl;
    return false;
  }
  std::sort(files.begin(), files.end());

  depth_ = static_cast<int>(files.size());
  width_ = 0;
  height_ = 0;

  std::vector<std::vector<uint8_t>> slices(depth_);

  for (int z = 0; z < depth_; ++z) {
    int w, h, channels;
    // Se fuerza a 1 canal: la paleta de estas imagenes es una rampa de
    // gris identidad (indice 0 -> RGB(0,0,0), indice 1 -> RGB(1,1,1)),
    // asi que el valor de gris resultante coincide con el indice original.
    unsigned char *data =
        stbi_load(files[z].string().c_str(), &w, &h, &channels, 1);
    if (!data) {
      std::cerr << "No se pudo cargar: " << files[z] << std::endl;
      return false;
    }
    if (width_ == 0 && height_ == 0) {
      width_ = w;
      height_ = h;
    } else if (w != width_ || h != height_) {
      std::cerr << "Dimensiones inconsistentes en: " << files[z] << " (" << w
                << "x" << h << " vs " << width_ << "x" << height_ << ")"
                << std::endl;
      stbi_image_free(data);
      return false;
    }
    slices[z].assign(data, data + static_cast<size_t>(w) * h);
    stbi_image_free(data);
  }

  grid_.assign(static_cast<size_t>(width_) * height_ * depth_, false);
  for (int z = 0; z < depth_; ++z) {
    const auto &slice = slices[z];
    for (int row = 0; row < height_; ++row) {
      // La fila 0 de la imagen es la parte superior; se invierte para
      // que el eje +y del volumen apunte "hacia arriba" en la escena.
      int y = height_ - 1 - row;
      for (int x = 0; x < width_; ++x) {
        if (slice[static_cast<size_t>(row) * width_ + x] != 0) {
          grid_[index(x, y, z)] = true;
        }
      }
    }
  }

  buildSurfaceList();

  std::cout << "Volumen cargado: " << width_ << "x" << height_ << "x" << depth_
            << " (" << depth_
            << " cortes), voxeles de superficie: " << surfaceVoxels_.size()
            << std::endl;
  return true;
}

void VoxelVolume::buildSurfaceList() {
  surfaceVoxels_.clear();
  static const int offsets[6][3] = {{1, 0, 0},  {-1, 0, 0}, {0, 1, 0},
                                    {0, -1, 0}, {0, 0, 1},  {0, 0, -1}};
  for (int z = 0; z < depth_; ++z) {
    for (int y = 0; y < height_; ++y) {
      for (int x = 0; x < width_; ++x) {
        if (!grid_[index(x, y, z)])
          continue;
        bool exposed = false;
        for (const auto &off : offsets) {
          if (!isActive(x + off[0], y + off[1], z + off[2])) {
            exposed = true;
            break;
          }
        }
        if (exposed) {
          surfaceVoxels_.push_back({x, y, z, 1});
        }
      }
    }
  }
}
