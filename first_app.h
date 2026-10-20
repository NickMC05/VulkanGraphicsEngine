#pragma once
#include "device.h"
#include "window.h"
#include "pipeline.h"

class FirstApp
{
    public:

        // Window dimensions
        static constexpr int WIDTH = 800;
        static constexpr int HEIGHT = 600;

        void run();

    private:

        // Create a window
        Window Window{WIDTH, HEIGHT, "Hello Vulkan!"};

        // Create a device associated with the window
        Device Device{Window};

        // Create a graphics pipeline with the specified shader file paths and default configuration info
        Pipeline Pipeline{
            Device,
            "shaders/simple_shader.vert.spv",
            "shaders/simple_shader.frag.spv",
            Pipeline::defaultPipelineConfigInfo(WIDTH, HEIGHT)};
};
