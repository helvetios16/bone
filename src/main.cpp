#include <iostream>
#include <string>

#include "Application.h"
#include "VoxelVolume.h"

int main(int argc, char **argv) {
  std::string dataFolder = (argc > 1) ? argv[1] : "serie 2";

  VoxelVolume volume;
  if (!volume.loadFromFolder(dataFolder)) {
    std::cerr << "No se pudo cargar el volumen desde: " << dataFolder
              << std::endl;
    return 1;
  }

  Application app(volume);
  if (!app.init()) {
    return 1;
  }
  app.run();
  return 0;
}
