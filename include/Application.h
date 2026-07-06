#pragma once
#include <memory>

#include "GLPlatform.h"
#include "Shader.h"
#include "VoxelVolume.h"

// Encapsula la ventana GLFW y el bucle de render. Por ahora dibuja un
// triangulo de color plano solo para verificar el pipeline de shaders;
// la geometria real (voxeles) llega en fases posteriores.
class Application {
public:
  Application() = default;
  ~Application();

  // Devuelve false si no se pudo inicializar GLFW o crear la ventana.
  bool init();
  void run();

private:
  GLFWwindow *window_ = nullptr;
  int fbWidth_ = 1280, fbHeight_ = 800;

  std::unique_ptr<Shader> shader_;
  unsigned int triangleVao_ = 0, triangleVbo_ = 0;

  VoxelVolume volume_;

  void renderFrame();

  void onFramebufferSize(int width, int height);
  void onKey(int key, int action);

  static void framebufferSizeCallback(GLFWwindow *window, int width,
                                      int height);
  static void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                          int mods);
};
