#pragma once
#include "window.h"
#include "pipeline.h"

class FirstApp {
    
    public:

        // Window dimensions
        static constexpr int WIDTH = 800;
        static constexpr int HEIGHT = 600;

        void run();

    private:

        // Create a window
        Window Window{WIDTH, HEIGHT, "Hello Vulkan!"};
        
        // Create a graphics pipeline
        Pipeline Pipeline{"shaders/simple_shader.vert.spv", "shaders/simple_shader.frag.spv"};
};
