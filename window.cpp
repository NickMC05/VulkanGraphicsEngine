#include "window.h"

Window::Window(int w, int h, std::string name) : width{w}, height{h}, windowName{name}
{
    initWindow();
}

Window::~Window()
{
    glfwDestroyWindow(window);
    glfwTerminate();
}

void Window::initWindow()
{
    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    // Create the GLFW window
    window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
}
