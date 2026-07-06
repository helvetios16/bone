#pragma once
#include "GLPlatform.h"

// Encapsula la ventana GLFW y el bucle de render. Por ahora solo limpia la
// pantalla con un color solido; la geometria llega en fases posteriores.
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

  void renderFrame();

  void onFramebufferSize(int width, int height);
  void onKey(int key, int action);

  static void framebufferSizeCallback(GLFWwindow *window, int width,
                                      int height);
  static void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                          int mods);
};
