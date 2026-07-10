#include "Application.h"
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iostream>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace {
const char *axisName(int axis) {
  return axis == 0 ? "X" : (axis == 1 ? "Y" : "Z");
}
} // namespace

Application::Application(const VoxelVolume &volume) : volume_(volume) {
  dims_[0] = volume_.width();
  dims_[1] = volume_.height();
  dims_[2] = volume_.depth();

  cuts_.maxValue[0] = dims_[0] / 2.0f;
  cuts_.maxValue[1] = dims_[1] / 2.0f;
  cuts_.maxValue[2] = dims_[2] / 2.0f;

  maxDim_ = static_cast<float>(std::max({dims_[0], dims_[1], dims_[2]}));

  light1_.color = glm::vec3(1.0f, 0.98f, 0.92f);
  light2_.color = glm::vec3(0.5f, 0.55f, 0.65f);
  updateLightPositions();
}

Application::~Application() {
  // Los unique_ptr (Shader/VoxelRenderer) deben liberarse con el contexto
  // GL todavia vigente, por eso se destruyen antes de glfwTerminate().
  renderer_.reset();
  shader_.reset();
  if (window_)
    glfwDestroyWindow(window_);
  glfwTerminate();
}

void Application::updateLightPositions() {
  // Luz principal arriba y al frente del modelo.
  light1_.position = glm::vec3(maxDim_ * 0.8f, maxDim_ * 1.2f, maxDim_ * 1.0f);
  // Luz secundaria suave desde el lado opuesto, para aclarar sombras.
  light2_.position =
      glm::vec3(-maxDim_ * 0.9f, maxDim_ * 0.3f, -maxDim_ * 0.6f);
}

void Application::printControls() const {
  std::cout
      << "\n=== Controles ===\n"
         "Mouse (arrastrar):  orbitar camara\n"
         "Rueda del mouse:    acercar / alejar\n"
         "R:                  reiniciar camara\n"
         "1 / 2 / 3:          activar/desactivar corte en eje X / Y / Z\n"
         "Tab:                seleccionar eje activo para ajustar el corte "
         "(actual: X)\n"
         "Flecha Arriba/Abajo:mover el plano de corte del eje seleccionado\n"
         "L:                  activar/desactivar luz secundaria\n"
         "T:                  alternar transparencia\n"
         "P:                  guardar captura de pantalla (screenshots/)\n"
         "ESC:                salir\n"
      << std::endl;
}

bool Application::init() {
  if (!glfwInit()) {
    std::cerr << "No se pudo inicializar GLFW" << std::endl;
    return false;
  }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
  glfwWindowHint(GLFW_SAMPLES, 4);

  window_ = glfwCreateWindow(
      fbWidth_, fbHeight_,
      "Visualizador de Hueso - Reconstruccion desde Tomografia", nullptr,
      nullptr);
  if (!window_) {
    std::cerr << "No se pudo crear la ventana GLFW" << std::endl;
    glfwTerminate();
    return false;
  }
  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);

  camera_ = std::make_unique<OrbitCamera>(glm::vec3(0.0f), maxDim_ * 1.6f);

  glfwSetWindowUserPointer(window_, this);
  glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);
  glfwSetMouseButtonCallback(window_, mouseButtonCallback);
  glfwSetCursorPosCallback(window_, cursorPosCallback);
  glfwSetScrollCallback(window_, scrollCallback);
  glfwSetKeyCallback(window_, keyCallback);

  glfwGetFramebufferSize(window_, &fbWidth_, &fbHeight_);
  glViewport(0, 0, fbWidth_, fbHeight_);

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_MULTISAMPLE);
  glEnable(GL_CLIP_DISTANCE0);
  glEnable(GL_CLIP_DISTANCE1);
  glEnable(GL_CLIP_DISTANCE2);
  glClearColor(0.10f, 0.11f, 0.14f, 1.0f);

  try {
    shader_ =
        std::make_unique<Shader>("shaders/voxel.vert", "shaders/voxel.frag");
  } catch (const std::exception &e) {
    std::cerr << "Error creando shader: " << e.what() << std::endl;
    return false;
  }
  renderer_ = std::make_unique<VoxelRenderer>(volume_.surfaceVoxels());

  printControls();
  std::cout << "Instancias renderizadas (voxeles de superficie): "
            << renderer_->instanceCount() << std::endl;
  return true;
}

void Application::run() {
  while (!glfwWindowShouldClose(window_)) {
    glfwPollEvents();
    renderFrame();
    glfwSwapBuffers(window_);
  }
}

void Application::renderFrame() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::mat4 projection = glm::perspective(
      glm::radians(45.0f),
      fbHeight_ > 0 ? static_cast<float>(fbWidth_) / fbHeight_ : 1.0f, 0.1f,
      maxDim_ * 20.0f);
  glm::mat4 view = camera_->viewMatrix();

  shader_->use();
  shader_->setMat4("uView", view);
  shader_->setMat4("uProjection", projection);
  shader_->setVec3("uCenter", volume_.centerVoxel());
  shader_->setFloat("uVoxelSize", 1.0f);
  shader_->setVec3("uViewPos", camera_->position());
  shader_->setVec3("uCutMax", cuts_.asUniform(dims_));

  shader_->setVec3("uMaterialAmbient", material_.ambient);
  shader_->setVec3("uMaterialDiffuse", material_.diffuse);
  shader_->setVec3("uMaterialSpecular", material_.specular);
  shader_->setFloat("uMaterialShininess", material_.shininess);

  shader_->setVec3("uLight1Pos", light1_.position);
  shader_->setVec3("uLight1Color", light1_.color);
  shader_->setVec3("uLight2Pos", light2_.position);
  shader_->setVec3("uLight2Color", light2_.color);
  shader_->setBool("uLight2Enabled", light2Enabled_);

  shader_->setFloat("uAlpha", alpha_);

  if (alpha_ < 1.0f) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
  }

  renderer_->draw();

  if (alpha_ < 1.0f) {
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
  }
}

void Application::saveScreenshot() const {
  int w = fbWidth_, h = fbHeight_;
  std::vector<unsigned char> pixels(static_cast<size_t>(w) * h * 3);
  glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

  // OpenGL entrega la imagen con origen abajo-izquierda; se invierte fila
  // por fila para que el PNG resultante se vea "derecho".
  std::vector<unsigned char> flipped(pixels.size());
  size_t rowSize = static_cast<size_t>(w) * 3;
  for (int row = 0; row < h; ++row) {
    memcpy(flipped.data() + row * rowSize,
           pixels.data() + (h - 1 - row) * rowSize, rowSize);
  }

  char filename[128];
  std::snprintf(filename, sizeof(filename), "screenshots/captura_%ld.png",
                static_cast<long>(std::time(nullptr)));
  stbi_write_png(filename, w, h, 3, flipped.data(), static_cast<int>(rowSize));
  std::cout << "Captura guardada: " << filename << std::endl;
}

// --- Input ---------------------------------------------------------------

void Application::onFramebufferSize(int width, int height) {
  fbWidth_ = width;
  fbHeight_ = height;
  glViewport(0, 0, width, height);
}

void Application::onMouseButton(int button, int action) {
  if (button == GLFW_MOUSE_BUTTON_LEFT) {
    dragging_ = (action == GLFW_PRESS);
    glfwGetCursorPos(window_, &lastCursorX_, &lastCursorY_);
  }
}

void Application::onCursorPos(double x, double y) {
  if (dragging_) {
    double dx = x - lastCursorX_;
    double dy = y - lastCursorY_;
    camera_->orbit(static_cast<float>(dx) * 0.3f,
                   static_cast<float>(-dy) * 0.3f);
  }
  lastCursorX_ = x;
  lastCursorY_ = y;
}

void Application::onScroll(double yoffset) {
  camera_->zoom(static_cast<float>(-yoffset) *
                (camera_->distance() * 0.1f + 1.0f));
}

void Application::onKey(int key, int action) {
  if (action != GLFW_PRESS && action != GLFW_REPEAT)
    return;

  switch (key) {
  case GLFW_KEY_ESCAPE:
    glfwSetWindowShouldClose(window_, GLFW_TRUE);
    break;
  case GLFW_KEY_R:
    camera_->reset();
    std::cout << "Camara reiniciada." << std::endl;
    break;
  case GLFW_KEY_1:
    cuts_.enabled[0] = !cuts_.enabled[0];
    std::cout << "Corte eje X: " << (cuts_.enabled[0] ? "ON" : "OFF")
              << std::endl;
    break;
  case GLFW_KEY_2:
    cuts_.enabled[1] = !cuts_.enabled[1];
    std::cout << "Corte eje Y: " << (cuts_.enabled[1] ? "ON" : "OFF")
              << std::endl;
    break;
  case GLFW_KEY_3:
    cuts_.enabled[2] = !cuts_.enabled[2];
    std::cout << "Corte eje Z: " << (cuts_.enabled[2] ? "ON" : "OFF")
              << std::endl;
    break;
  case GLFW_KEY_TAB:
    cuts_.selectedAxis = (cuts_.selectedAxis + 1) % 3;
    std::cout << "Eje seleccionado para ajustar corte: "
              << axisName(cuts_.selectedAxis) << std::endl;
    break;
  case GLFW_KEY_UP:
    cuts_.maxValue[cuts_.selectedAxis] =
        std::min(cuts_.maxValue[cuts_.selectedAxis] + 5.0f,
                 static_cast<float>(dims_[cuts_.selectedAxis] - 1));
    std::cout << "Corte " << axisName(cuts_.selectedAxis) << " = "
              << cuts_.maxValue[cuts_.selectedAxis] << std::endl;
    break;
  case GLFW_KEY_DOWN:
    cuts_.maxValue[cuts_.selectedAxis] =
        std::max(cuts_.maxValue[cuts_.selectedAxis] - 5.0f, 0.0f);
    std::cout << "Corte " << axisName(cuts_.selectedAxis) << " = "
              << cuts_.maxValue[cuts_.selectedAxis] << std::endl;
    break;
  case GLFW_KEY_L:
    light2Enabled_ = !light2Enabled_;
    std::cout << "Luz secundaria: " << (light2Enabled_ ? "ON" : "OFF")
              << std::endl;
    break;
  case GLFW_KEY_T:
    alpha_ = (alpha_ > 0.5f) ? 0.35f : 1.0f;
    std::cout << "Transparencia: " << (alpha_ < 1.0f ? "ON" : "OFF")
              << std::endl;
    break;
  case GLFW_KEY_P:
    saveScreenshot();
    break;
  default:
    break;
  }
}

// --- Trampolines estaticos de GLFW ----------------------------------------

void Application::framebufferSizeCallback(GLFWwindow *window, int width,
                                          int height) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onFramebufferSize(width, height);
}
void Application::mouseButtonCallback(GLFWwindow *window, int button,
                                      int action, int /*mods*/) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onMouseButton(button, action);
}
void Application::cursorPosCallback(GLFWwindow *window, double x, double y) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onCursorPos(x, y);
}
void Application::scrollCallback(GLFWwindow *window, double /*xoffset*/,
                                 double yoffset) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onScroll(yoffset);
}
void Application::keyCallback(GLFWwindow *window, int key, int /*scancode*/,
                              int action, int /*mods*/) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onKey(key, action);
}
