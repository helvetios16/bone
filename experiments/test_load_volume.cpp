#include "VoxelVolume.h"
#include <cstdio>

int main() {
  VoxelVolume volume;
  if (!volume.loadFromFolder("serie 2")) {
    printf("fallo la carga\n");
    return 1;
  }
  printf("dims: %dx%dx%d\n", volume.width(), volume.height(), volume.depth());
  printf("voxeles activos: %zu\n", volume.countActive());
  printf("voxeles de superficie: %zu\n", volume.surfaceVoxels().size());
  return 0;
}
