#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

namespace GameEditor {

Camera::Camera()
    : yaw(45.0f), pitch(32.0f), distance(14.0f), target(0.0f, 0.0f, 0.0f) {
}

void Camera::Orbit(float deltaYawDegrees, float deltaPitchDegrees) {
    yaw += deltaYawDegrees;
    pitch += deltaPitchDegrees;
    pitch = std::max(-89.0f, std::min(89.0f, pitch));
}

void Camera::Zoom(float delta) {
    distance += delta;
    distance = std::max(2.0f, std::min(120.0f, distance));
}

glm::vec3 Camera::GetEyePosition() const {
    float yawRad = glm::radians(yaw);
    float pitchRad = glm::radians(pitch);

    float x = distance * std::cos(pitchRad) * std::cos(yawRad);
    float y = distance * std::sin(pitchRad);
    float z = distance * std::cos(pitchRad) * std::sin(yawRad);

    return target + glm::vec3(x, y, z);
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(GetEyePosition(), target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::GetProjectionMatrix(float aspectRatio) const {
    if (aspectRatio <= 0.0f) {
        aspectRatio = 1.0f;
    }
    return glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 500.0f);
}

}
