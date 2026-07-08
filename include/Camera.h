#pragma once

#include <glm/glm.hpp>

namespace GameEditor {

class Camera {
public:
    Camera();

    void Orbit(float deltaYawDegrees, float deltaPitchDegrees);
    void Zoom(float delta);

    glm::vec3 GetEyePosition() const;
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix(float aspectRatio) const;

    float yaw;
    float pitch;
    float distance;
    glm::vec3 target;
};

}
