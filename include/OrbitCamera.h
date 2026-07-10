#pragma once
#include <glm/glm.hpp>

// Camara orbital (arcball) interactiva: rota alrededor de un punto objetivo
// (arrastre de mouse), acerca/aleja (scroll) y permite volver a un estado
// inicial.
class OrbitCamera {
public:
  OrbitCamera(glm::vec3 target, float distance);

  void orbit(float deltaYawDeg, float deltaPitchDeg);
  void zoom(float deltaDistance);
  void reset();

  glm::mat4 viewMatrix() const;
  glm::vec3 position() const;
  glm::vec3 target() const { return target_; }
  float distance() const { return distance_; }

private:
  glm::vec3 target_;
  glm::vec3 initialTarget_;
  float distance_;
  float initialDistance_;
  // yaw=0 mira a lo largo del eje +x, perpendicular al eje z (que en este
  // volumen es el eje largo del hueso, un slice por corte tomografico);
  // con yaw=-90 la camara mira casi de punta por el eje z y el hueso se ve
  // como un bulto corto en vez de su silueta alargada.
  float yawDeg_ = -20.0f;  // rotacion horizontal alrededor de target
  float pitchDeg_ = 12.0f; // rotacion vertical
};
