#pragma once
#include <glm/glm.hpp>

// Material Phong (ambiental + difusa + especular) para los voxeles del hueso.
struct Material {
  glm::vec3 ambient;
  glm::vec3 diffuse;
  glm::vec3 specular;
  float shininess;
};

struct Light {
  glm::vec3 position;
  glm::vec3 color;
};

// Configuracion por defecto: tono marfil/beige claro para simular hueso.
inline Material boneMaterial() {
  return Material{glm::vec3(0.28f, 0.25f, 0.20f),
                  glm::vec3(0.88f, 0.83f, 0.68f),
                  glm::vec3(0.35f, 0.33f, 0.30f), 24.0f};
}
