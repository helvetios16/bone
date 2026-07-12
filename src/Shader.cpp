#include "Shader.h"
#include "GLPlatform.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string Shader::readFile(const std::string &path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("No se pudo abrir el shader: " + path);
  }
  std::stringstream ss;
  ss << file.rdbuf();
  return ss.str();
}

unsigned int Shader::compile(unsigned int type, const std::string &src,
                             const std::string &debugName) {
  unsigned int shader = glCreateShader(type);
  const char *csrc = src.c_str();
  glShaderSource(shader, 1, &csrc, nullptr);
  glCompileShader(shader);

  int success = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char log[1024];
    glGetShaderInfoLog(shader, 1024, nullptr, log);
    std::cerr << "Error compilando shader (" << debugName << "):\n"
              << log << std::endl;
    throw std::runtime_error("Fallo de compilacion de shader: " + debugName);
  }
  return shader;
}

Shader::Shader(const std::string &vertPath, const std::string &fragPath) {
  std::string vertSrc = readFile(vertPath);
  std::string fragSrc = readFile(fragPath);

  unsigned int vert = compile(GL_VERTEX_SHADER, vertSrc, vertPath);
  unsigned int frag = compile(GL_FRAGMENT_SHADER, fragSrc, fragPath);

  id = glCreateProgram();
  glAttachShader(id, vert);
  glAttachShader(id, frag);
  glLinkProgram(id);

  int success = 0;
  glGetProgramiv(id, GL_LINK_STATUS, &success);
  if (!success) {
    char log[1024];
    glGetProgramInfoLog(id, 1024, nullptr, log);
    std::cerr << "Error enlazando shader program:\n" << log << std::endl;
    throw std::runtime_error("Fallo de link de shader program");
  }

  glDeleteShader(vert);
  glDeleteShader(frag);
}

Shader::~Shader() {
  if (id != 0)
    glDeleteProgram(id);
}

void Shader::use() const { glUseProgram(id); }

void Shader::setMat4(const std::string &name, const glm::mat4 &value) const {
  glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE,
                     &value[0][0]);
}
void Shader::setVec3(const std::string &name, const glm::vec3 &value) const {
  glUniform3fv(glGetUniformLocation(id, name.c_str()), 1, &value[0]);
}
void Shader::setFloat(const std::string &name, float value) const {
  glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}
void Shader::setInt(const std::string &name, int value) const {
  glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}
void Shader::setBool(const std::string &name, bool value) const {
  glUniform1i(glGetUniformLocation(id, name.c_str()), value ? 1 : 0);
}
