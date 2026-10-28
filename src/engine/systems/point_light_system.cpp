#include "point_light_system.h"
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <array>
#include <cassert>
#include <map>
#include <stdexcept>

struct PointLightPushConstants
{
    glm::vec4 position{};
    glm::vec4 color{};
    float radius;
};

PointLightSystem::PointLightSystem(Device &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout)
    : device{device}
{
    createPipelineLayout(globalSetLayout);
    createPipeline(renderPass);
}

PointLightSystem::~PointLightSystem()
{
    vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
}

void PointLightSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout)
{
    // Define a push constant range for passing data to shaders
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(PointLightPushConstants);

    // Create a vector of descriptor set layouts, including the global descriptor set layout
    std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

    // Set up the pipeline layout create info structure
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
    pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        throw std::runtime_error("failed to create pipeline layout!");
}

void PointLightSystem::createPipeline(VkRenderPass renderPass)
{
    assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");

    // Set up the pipeline configuration info with default values
    PipelineConfigInfo pipelineConfig{};
    Pipeline::defaultPipelineConfigInfo(pipelineConfig);
    Pipeline::enableAlphaBlending(pipelineConfig);
    pipelineConfig.attributeDescriptions.clear();
    pipelineConfig.bindingDescriptions.clear();
    pipelineConfig.renderPass = renderPass;
    pipelineConfig.pipelineLayout = pipelineLayout;
    pipeline = std::make_unique<Pipeline>(
        device,
        "shaders/point_light.vert.spv",
        "shaders/point_light.frag.spv",
        pipelineConfig);
}

void PointLightSystem::update(FrameInfo &frameInfo, GlobalUbo &ubo)
{
    // Rotate the point lights around the Y-axis based on the frame time
    auto rotateLight = glm::rotate(glm::mat4(1.f), 0.5f * frameInfo.frameTime, {0.f, -1.f, 0.f});
    int lightIndex = 0;

    for (auto& kv : frameInfo.gameObjects)
    {
        auto& obj = kv.second;
        if (obj.pointLight == nullptr) continue;

        // Ensure that the number of point lights does not exceed the maximum allowed
        assert(lightIndex < MAX_LIGHTS && "Point lights exceed maximum specified");

        // Update light position
        obj.transform.translation = glm::vec3(rotateLight * glm::vec4(obj.transform.translation, 1.f));

        // Copy light to ubo
        ubo.pointLights[lightIndex].position = glm::vec4(obj.transform.translation, 1.f);
        ubo.pointLights[lightIndex].color = glm::vec4(obj.color, obj.pointLight->lightIntensity);

        lightIndex += 1;
    }

    ubo.numLights = lightIndex;
}

void PointLightSystem::render(FrameInfo &frameInfo)
{
    // Sort lights
    std::map<float, GameObject::id_t> sorted;
    for (auto& kv : frameInfo.gameObjects)
    {
        auto& obj = kv.second;
        if (obj.pointLight == nullptr) continue;

        // Calculate the distance from the camera to the point light
        auto offset = frameInfo.camera.getPosition() - obj.transform.translation;
        float distSquared = glm::dot(offset, offset);
        sorted[distSquared] = obj.getId();
    }

    // Bind the graphics pipeline to the command buffer
    pipeline->bind(frameInfo.commandBuffer);

    // Bind the global descriptor set to the command buffer for the current frame
    vkCmdBindDescriptorSets(
        frameInfo.commandBuffer,
        VK_PIPELINE_BIND_POINT_GRAPHICS,
        pipelineLayout,
        0,
        1,
        &frameInfo.globalDescriptorSet,
        0,
        nullptr);

    // Iterate through the game objects and render the point lights using push constants
    for (auto it = sorted.rbegin(); it != sorted.rend(); ++it)
    {
        // Use game obj id to find light object
        auto& obj = frameInfo.gameObjects.at(it->second);

        // Set up the push constants for the point light's position, color, and radius
        PointLightPushConstants push{};
        push.position = glm::vec4(obj.transform.translation, 1.f);
        push.color = glm::vec4(obj.color, obj.pointLight->lightIntensity);
        push.radius = obj.transform.scale.x;

        // Push the point light data to the shaders using push constants
        vkCmdPushConstants(
            frameInfo.commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(PointLightPushConstants),
            &push);

        // Draw a quad (6 vertices) to represent the point light in the scene
        vkCmdDraw(frameInfo.commandBuffer, 6, 1, 0, 0);
    }
}
