#include "OrbitCamera.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

OrbitCamera::OrbitCamera(glm::vec3 target, float distance)
    : target_(target), initialTarget_(target), distance_(distance),
      initialDistance_(distance) {}

void OrbitCamera::orbit(float deltaYawDeg, float deltaPitchDeg) {
  yawDeg_ += deltaYawDeg;
  pitchDeg_ = std::clamp(pitchDeg_ + deltaPitchDeg, -89.0f, 89.0f);
}

void OrbitCamera::zoom(float deltaDistance) {
  distance_ =
      std::clamp(distance_ + deltaDistance, 1.0f, initialDistance_ * 10.0f);
}

void OrbitCamera::reset() {
  target_ = initialTarget_;
  distance_ = initialDistance_;
  yawDeg_ = -20.0f;
  pitchDeg_ = 12.0f;
}

glm::vec3 OrbitCamera::position() const {
  float yaw = glm::radians(yawDeg_);
  float pitch = glm::radians(pitchDeg_);
  // dir apunta del objetivo hacia la camara (offset esferico estandar),
  // por eso se SUMA al target en vez de restarse.
  glm::vec3 dir(std::cos(pitch) * std::cos(yaw), std::sin(pitch),
                std::cos(pitch) * std::sin(yaw));
  return target_ + dir * distance_;
}

glm::mat4 OrbitCamera::viewMatrix() const {
  return glm::lookAt(position(), target_, glm::vec3(0.0f, 1.0f, 0.0f));
}
