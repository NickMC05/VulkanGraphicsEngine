#include "first_app.h"
#include "camera.h"
#include "keyboard_movement_controller.h"
#include "simple_render_system.h"
#include <array>
#include <chrono>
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
    // Create a simple render system for rendering game objects
    SimpleRenderSystem simpleRenderSystem{device, renderer.getSwapChainRenderPass()};

    // Create a camera and a viewer object for controlling the camera's position and orientation
    Camera camera{};
    auto viewerObject = GameObject::createGameObject();
    KeyboardMovementController cameraController{};

    // Set the camera's projection matrix to an orthographic/perspective projection based on the aspect ratio of the renderer
    auto currentTime = std::chrono::high_resolution_clock::now();

    while (!window.shouldClose())
    {
        // Poll for window events (e.g., keyboard, mouse, etc.)
        glfwPollEvents();

        // Calculate the time elapsed since the last frame to determine the delta time (dt)
        auto newTime = std::chrono::high_resolution_clock::now();
        float frameTime = std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
        currentTime = newTime;

        // Move the camera based on user input and update the camera's view matrix accordingly
        cameraController.moveInPlaneXZ(window.getGLFWwindow(), frameTime, viewerObject);
        camera.setViewYXZ(viewerObject.transform.translation, viewerObject.transform.rotation);

        // Set the camera's projection matrix to a perspective projection with a field of view of 50 degrees, the aspect ratio of the renderer, and near/far clipping planes
        float aspect = renderer.getAspectRatio();
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 10.f);

        if (auto commandBuffer = renderer.beginFrame())
        {
            // Begin the render pass for the swap chain and render the game objects using the simple render system
            renderer.beginSwapChainRenderPass(commandBuffer);
            simpleRenderSystem.renderGameObjects(commandBuffer, gameObjects, camera);
            renderer.endSwapChainRenderPass(commandBuffer);
            renderer.endFrame();
        }
    }

    // Wait for the device to finish all operations before exiting
    vkDeviceWaitIdle(device.device());
}

void FirstApp::loadGameObjects()
{
    // Flat vase
    std::shared_ptr<Model> model = Model::createModelFromFile(device, "models/testing/flat_vase.obj");
    auto flatVase = GameObject::createGameObject();
    flatVase.model = model;
    flatVase.transform.translation = {-.5f, .5f, 2.5f};
    flatVase.transform.scale = {3.f, 1.5f, 3.f};
    gameObjects.push_back(std::move(flatVase));

    // Smooth vase
    model = Model::createModelFromFile(device, "models/testing/smooth_vase.obj");
    auto smoothVase = GameObject::createGameObject();
    smoothVase.model = model;
    smoothVase.transform.translation = {.5f, .5f, 2.5f};
    smoothVase.transform.scale = {3.f, 1.5f, 3.f};
    gameObjects.push_back(std::move(smoothVase));

    // Robot Copernicus
    model = Model::createModelFromFile(device, "models/robot-copernicus/source/low.zip/low.obj");
    auto gameObject = GameObject::createGameObject();
    gameObject.model = model;
    gameObject.transform.translation = {0.f, 0.5f, 3.5f};
    gameObject.transform.rotation = {glm::radians(180.f), .0f, .0f};
    gameObject.transform.scale = glm::vec3{0.5f};
    gameObjects.push_back(std::move(gameObject));
}
