#pragma once
#include <glm/glm.hpp>
#include <memory>
#include <string>

#include "GLPlatform.h"
#include "Lighting.h"
#include "OrbitCamera.h"
#include "Shader.h"
#include "VoxelRenderer.h"
#include "VoxelVolume.h"

// Corte por plano: por eje, si esta activo y hasta que coordenada de la
// rejilla se muestran los voxeles (los que superan el valor se ocultan).
struct CutPlanes {
  bool enabled[3] = {false, false, false};
  float maxValue[3] = {0.0f, 0.0f, 0.0f};
  int selectedAxis = 0; // eje que las flechas arriba/abajo ajustan

  glm::vec3 asUniform(const int dims[3]) const {
    return glm::vec3(enabled[0] ? maxValue[0] : static_cast<float>(dims[0]),
                     enabled[1] ? maxValue[1] : static_cast<float>(dims[1]),
                     enabled[2] ? maxValue[2] : static_cast<float>(dims[2]));
  }
};

// Encapsula la ventana GLFW, el estado de interaccion (camara, cortes, luces)
// y el bucle de render. main.cpp solo crea el volumen y llama a run().
class Application {
public:
  explicit Application(const VoxelVolume &volume);
  ~Application();

  // Devuelve false si no se pudo inicializar GLFW/la ventana/los shaders.
  bool init();
  void run();

private:
  const VoxelVolume &volume_;
  GLFWwindow *window_ = nullptr;
  int fbWidth_ = 1280, fbHeight_ = 800;

  std::unique_ptr<OrbitCamera> camera_;
  std::unique_ptr<Shader> shader_;
  std::unique_ptr<VoxelRenderer> renderer_;

  CutPlanes cuts_;
  int dims_[3];
  bool light2Enabled_ = true;
  float alpha_ = 1.0f;

  bool dragging_ = false;
  double lastCursorX_ = 0.0, lastCursorY_ = 0.0;

  Material material_ = boneMaterial();
  Light light1_, light2_;
  float maxDim_ = 1.0f;

  void printControls() const;
  void updateLightPositions();
  void renderFrame();
  void saveScreenshot() const;

  // Manejo de input (metodos de instancia, invocados desde los trampolines
  // estaticos de GLFW via glfwGetWindowUserPointer).
  void onFramebufferSize(int width, int height);
  void onMouseButton(int button, int action);
  void onCursorPos(double x, double y);
  void onScroll(double yoffset);
  void onKey(int key, int action);

  static void framebufferSizeCallback(GLFWwindow *window, int width,
                                      int height);
  static void mouseButtonCallback(GLFWwindow *window, int button, int action,
                                  int mods);
  static void cursorPosCallback(GLFWwindow *window, double x, double y);
  static void scrollCallback(GLFWwindow *window, double xoffset,
                             double yoffset);
  static void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                          int mods);
};
