#pragma once
#include "camera.h"
#include "device.h"
#include "frame_info.h"
#include "game_object.h"
#include "pipeline.h"
#include <memory>
#include <vector>

class SimpleRenderSystem
{
    public:

        SimpleRenderSystem(Device &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
        ~SimpleRenderSystem();

        SimpleRenderSystem(const SimpleRenderSystem &) = delete;
        SimpleRenderSystem &operator=(const SimpleRenderSystem &) = delete;

        void renderGameObjects(
            FrameInfo &frameInfo,
            std::vector<GameObject> &gameObjects);

    private:

        void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
        void createPipeline(VkRenderPass renderPass);

        Device &device;

        std::unique_ptr<Pipeline> pipeline;
        VkPipelineLayout pipelineLayout;
};
