#pragma once
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

class Camera
{
    public:

        // Set the camera's projection matrix to orthographic/perspective projection with the given parameters
        void setOrthographicProjection(float left, float right, float top, float bottom, float near, float far);
        void setPerspectiveProjection(float fovy, float aspect, float near, float far);

        // Get the current projection matrix of the camera
        const glm::mat4 &getProjection() const { return projectionMatrix; }

    private:

        glm::mat4 projectionMatrix{1.f};
};
