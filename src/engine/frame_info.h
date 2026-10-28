#pragma once
#include "camera.h"
#include "game_object.h"
#include <vulkan/vulkan.h>

#define MAX_LIGHTS 10

struct PointLight
{
    glm::vec4 position{};   // Ignore w
    glm::vec4 color{};      // w = intensity
};

// Push constant data structure for passing data to shaders
struct GlobalUbo
{
    glm::mat4 projection{1.f};
    glm::mat4 view{1.f};
    glm::mat4 inverseView{1.f};
    glm::vec4 ambientLightColor{1.f, 1.f, 1.f, .05f};   // w = ambient intensity
    PointLight pointLights[MAX_LIGHTS];
    int numLights;
};

// FrameInfo structure to hold information about the current frame being rendered
struct FrameInfo
{
    int frameIndex;
    float frameTime;
    VkCommandBuffer commandBuffer;
    Camera &camera;
    VkDescriptorSet globalDescriptorSet;
    GameObject::Map &gameObjects;
};
