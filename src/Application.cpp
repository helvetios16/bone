#include "Application.h"
#include <iostream>

Application::~Application() {
  if (window_)
    glfwDestroyWindow(window_);
  glfwTerminate();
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

  return true;
}

void Application::run() {
  while (!glfwWindowShouldClose(window_)) {
    glfwPollEvents();
    renderFrame();
    glfwSwapBuffers(window_);
  }
}

void Application::renderFrame() { glClear(GL_COLOR_BUFFER_BIT); }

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
