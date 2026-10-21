#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>

class Window
{
    public:

        // Window constructor and destructor
        Window(int w, int h, std::string name);
        ~Window();
        Window(const Window &) = delete;
        Window &operator=(const Window &) = delete;
        
        // Check if the window should close
        bool shouldClose() { return glfwWindowShouldClose(window); }

        // Get the window extent
        VkExtent2D getExtent() { return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)}; }

        // Create a Vulkan surface for the window
        void createWindowSurface(VkInstance instance, VkSurfaceKHR *surface);
        
    private:
    
        // Initialize the window
        void initWindow();

        // Window dimensions
        const int width;
        const int height;

        // Window name
        std::string windowName;
        
        // GLFW window handle
        GLFWwindow *window;
};
