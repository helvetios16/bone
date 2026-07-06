#include "Application.h"
#include <glm/glm.hpp>
#include <iostream>

Application::~Application() {
  // El shader y los buffers deben liberarse con el contexto GL todavia
  // vigente, por eso se destruyen antes de glfwTerminate().
  if (triangleVbo_)
    glDeleteBuffers(1, &triangleVbo_);
  if (triangleVao_)
    glDeleteVertexArrays(1, &triangleVao_);
  shader_.reset();
  if (window_)
    glfwDestroyWindow(window_);
  glfwTerminate();
}

bool Application::init() {
  if (!volume_.loadFromFolder("serie 2")) {
    std::cerr << "No se pudo cargar el volumen" << std::endl;
    return false;
  }
  std::cout << "Volumen cargado: " << volume_.width() << "x" << volume_.height()
            << "x" << volume_.depth()
            << " | voxeles activos: " << volume_.countActive()
            << " | voxeles de superficie: " << volume_.surfaceVoxels().size()
            << std::endl;

  if (!glfwInit()) {
    std::cerr << "No se pudo inicializar GLFW" << std::endl;
    return false;
  }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

  window_ =
      glfwCreateWindow(fbWidth_, fbHeight_, "Tomografia", nullptr, nullptr);
  if (!window_) {
    std::cerr << "No se pudo crear la ventana GLFW" << std::endl;
    glfwTerminate();
    return false;
  }
  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);

  glfwSetWindowUserPointer(window_, this);
  glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);
  glfwSetKeyCallback(window_, keyCallback);

  glfwGetFramebufferSize(window_, &fbWidth_, &fbHeight_);
  glViewport(0, 0, fbWidth_, fbHeight_);
  glClearColor(0.10f, 0.11f, 0.14f, 1.0f);

  try {
    shader_ =
        std::make_unique<Shader>("shaders/basic.vert", "shaders/basic.frag");
  } catch (const std::exception &e) {
    std::cerr << "Error creando shader: " << e.what() << std::endl;
    return false;
  }

  float vertices[] = {
      0.0f, 0.6f, 0.0f, -0.6f, -0.6f, 0.0f, 0.6f, -0.6f, 0.0f,
  };
  glGenVertexArrays(1, &triangleVao_);
  glGenBuffers(1, &triangleVbo_);
  glBindVertexArray(triangleVao_);
  glBindBuffer(GL_ARRAY_BUFFER, triangleVbo_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);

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
  glClear(GL_COLOR_BUFFER_BIT);

  shader_->use();
  shader_->setVec3("uColor", glm::vec3(0.85f, 0.75f, 0.55f));
  glBindVertexArray(triangleVao_);
  glDrawArrays(GL_TRIANGLES, 0, 3);
  glBindVertexArray(0);
}

void Application::onFramebufferSize(int width, int height) {
  fbWidth_ = width;
  fbHeight_ = height;
  glViewport(0, 0, width, height);
}

void Application::onKey(int key, int action) {
  if (action != GLFW_PRESS)
    return;
  if (key == GLFW_KEY_ESCAPE)
    glfwSetWindowShouldClose(window_, GLFW_TRUE);
}

void Application::framebufferSizeCallback(GLFWwindow *window, int width,
                                          int height) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onFramebufferSize(width, height);
}

void Application::keyCallback(GLFWwindow *window, int key, int /*scancode*/,
                              int action, int /*mods*/) {
  static_cast<Application *>(glfwGetWindowUserPointer(window))
      ->onKey(key, action);
}
