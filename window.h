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

        bool shouldClose() { return glfwWindowShouldClose(window); }
        VkExtent2D getExtent() { return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)}; }
        bool wasWindowResized() { return framebufferResized; }
        void resetWindowResizedFlag() { framebufferResized = false; }
        GLFWwindow *getGLFWwindow() const { return window; }

        // Create a Vulkan surface for the window
        void createWindowSurface(VkInstance instance, VkSurfaceKHR *surface);
        
    private:

        // Callback function for window resize events
        static void framebufferResizeCallback(GLFWwindow *window, int width, int height);
    
        // Initialize the window
        void initWindow();

        // Window dimensions
        int width;
        int height;
        bool framebufferResized = false;

        // Window name
        std::string windowName;
        
        // GLFW window handle
        GLFWwindow *window;
};
