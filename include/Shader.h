#pragma once
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
  unsigned int id = 0;

  Shader(const std::string &vertPath, const std::string &fragPath);
  ~Shader();

  void use() const;
  void setMat4(const std::string &name, const glm::mat4 &value) const;
  void setVec3(const std::string &name, const glm::vec3 &value) const;
  void setFloat(const std::string &name, float value) const;
  void setInt(const std::string &name, int value) const;
  void setBool(const std::string &name, bool value) const;

private:
  static std::string readFile(const std::string &path);
  static unsigned int compile(unsigned int type, const std::string &src,
                              const std::string &debugName);
};
