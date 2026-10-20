#include "first_app.h"

void FirstApp::run()
{
    while (!Window.shouldClose())
    {
        glfwPollEvents();
    }
}
