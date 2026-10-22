#include "window.h"
#include <stdexcept>

Window::Window(int w, int h, std::string name) : width{w}, height{h}, windowName{name}
{
    initWindow();
}

Window::~Window()
{
    glfwDestroyWindow(window);
    glfwTerminate();
}

void Window::createWindowSurface(VkInstance instance, VkSurfaceKHR *surface)
{
    if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS)
        throw std::runtime_error("failed to craete window surface");
}

void Window::framebufferResizeCallback(GLFWwindow *window, int width, int height)
{
    // Retrieve the Window instance associated with the GLFW window and update its framebufferResized flag and dimensions
    auto windowPtr = reinterpret_cast<Window *>(glfwGetWindowUserPointer(window));
    windowPtr->framebufferResized = true;
    windowPtr->width = width;
    windowPtr->height = height;
}

void Window::initWindow()
{
    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    // Create the GLFW window with the specified dimensions and title, and set up user pointer and framebuffer size callback
    window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}
