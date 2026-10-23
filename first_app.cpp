#include "first_app.h"
#include "simple_render_system.h"
#include <array>
#include <stdexcept>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

FirstApp::FirstApp()
{
    loadGameObjects();
}

FirstApp::~FirstApp() {}

void FirstApp::run()
{
    // Create an instance of the SimpleRenderSystem class, which handles rendering of game objects
    SimpleRenderSystem simpleRenderSystem{device, renderer.getSwapChainRenderPass()};

    while (!window.shouldClose())
    {
        // Poll for window events (e.g., keyboard, mouse, etc.)
        glfwPollEvents();

        if (auto commandBuffer = renderer.beginFrame())
        {
            // Begin the render pass for the swap chain
            renderer.beginSwapChainRenderPass(commandBuffer);

            // Render the game objects using the provided command buffer
            simpleRenderSystem.renderGameObjects(commandBuffer, gameObjects);

            // End the render pass for the swap chain
            renderer.endSwapChainRenderPass(commandBuffer);

            // End the frame and present the rendered image
            renderer.endFrame();
        }
    }

    // Wait for the device to finish all operations before exiting
    vkDeviceWaitIdle(device.device());
}

void FirstApp::loadGameObjects()
{
    std::vector<Model::Vertex> vertices{
        { {  0.0f, -0.5f }, { 1.0f, 0.0f, 0.0f } },
        { {  0.5f,  0.5f }, { 0.0f, 1.0f, 0.0f } },
        { { -0.5f,  0.5f }, { 0.0f, 0.0f, 1.0f } }};

    // Create a shared pointer to a Model instance using the device and vertex data
    auto model = std::make_shared<Model>(device, vertices);

    // Create a GameObject instance for the triangle
    auto triangle = GameObject::createGameObject();
    triangle.model = model;
    triangle.color = {.1f, .8f, .1f};

    // Set the transformation properties for the triangle GameObject
    triangle.transform2d.translation.x = .2f;
    triangle.transform2d.scale = {2.f, .5f};
    triangle.transform2d.rotation = .25f * glm::two_pi<float>();

    // Add the triangle GameObject to the gameObjects vector
    gameObjects.push_back(std::move(triangle));
}
