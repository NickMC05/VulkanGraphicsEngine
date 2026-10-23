#pragma once
#include "window.h"
#include "device.h"
#include "swap_chain.h"
#include "pipeline.h"
#include "model.h"
#include "game_object.h"
#include <memory>
#include <vector>

class FirstApp
{
    public:

        // Window dimensions
        static constexpr int WIDTH = 800;
        static constexpr int HEIGHT = 600;

        // Constructor and destructor
        FirstApp();
        ~FirstApp();
        FirstApp(const FirstApp &) = delete;
        FirstApp &operator=(const FirstApp &) = delete;

        void run();

    private:

        void loadGameObjects();
        void createPipelineLayout();
        void createPipeline();
        void createCommandBuffers();
        void freeCommandBuffers();
        void drawFrame();
        void recreateSwapChain();
        void recordCommandBuffer(int imageIndex);
        void renderGameObjects(VkCommandBuffer commandBuffer);

        // Create a window
        Window Window{WIDTH, HEIGHT, "Hello Vulkan!"};

        // Create a device associated with the window
        Device Device{Window};

        // Create a swap chain for the device and window
        std::unique_ptr<SwapChain> swapChain;

        // Create a graphics pipeline for the device and swap chain
        std::unique_ptr<Pipeline> pipeline;

        // Create a pipeline layout for the graphics pipeline
        VkPipelineLayout pipelineLayout;

        // Create command buffers for rendering
        std::vector<VkCommandBuffer> commandBuffers;

        // Create a model for rendering
        std::vector<GameObject> gameObjects;
};
