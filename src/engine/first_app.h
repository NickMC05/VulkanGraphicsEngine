#pragma once
#include "descriptors.h"
#include "device.h"
#include "game_object.h"
#include "renderer.h"
#include "window.h"
#include "imgui.h"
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

        Window window{WIDTH, HEIGHT, "Hello Vulkan!"};
        Device device{window};
        Renderer renderer{window, device};

        std::unique_ptr<DescriptorPool> globalPool{};
        std::unique_ptr<DescriptorSetLayout> textureSetLayout{};
        GameObject::Map gameObjects;
        bool imguiInitialized = false;
};
