#include "first_app.h"
#include "buffer.h"
#include "camera.h"
#include "keyboard_movement_controller.h"
#include "systems/simple_render_system.h"
#include "systems/point_light_system.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#include <array>
#include <chrono>
#include <stdexcept>
#include <numeric>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

FirstApp::FirstApp()
{
    // Create a descriptor pool for allocating descriptor sets for uniform buffers
    globalPool = DescriptorPool::Builder(device)
        .setMaxSets(SwapChain::MAX_FRAMES_IN_FLIGHT + 100)
        .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, SwapChain::MAX_FRAMES_IN_FLIGHT)
        .addPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 600)
        .build();

    textureSetLayout = DescriptorSetLayout::Builder(device)
        .addBinding(0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .addBinding(1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .addBinding(2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .addBinding(3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .addBinding(4, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .addBinding(5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
        .build();

    loadGameObjects();
}

FirstApp::~FirstApp()
{
    if (imguiInitialized)
    {
        ImGui_ImplVulkan_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
}

void FirstApp::run()
{
    // Create UBO buffers for each frame in flight to store global uniform data
    std::vector<std::unique_ptr<Buffer>> uboBuffers(SwapChain::MAX_FRAMES_IN_FLIGHT);
    for (int i = 0; i < uboBuffers.size(); i++)
    {
        uboBuffers[i] = std::make_unique<Buffer>(
            device,
            sizeof(GlobalUbo),
            1,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
        uboBuffers[i]->map();
    }

    // Create a descriptor set layout for the global uniform buffer and allocate descriptor sets for each frame in flight
    auto globalSetLayout = DescriptorSetLayout::Builder(device)
                            .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
                            .build();

    // Create descriptor sets for each frame in flight and write the UBO buffer info to the descriptor sets
    std::vector<VkDescriptorSet> globalDescriptorSets(SwapChain::MAX_FRAMES_IN_FLIGHT);
    for (int i = 0; i < globalDescriptorSets.size(); i++) {
        auto bufferInfo = uboBuffers[i]->descriptorInfo();
        DescriptorWriter(*globalSetLayout, *globalPool)
            .writeBuffer(0, &bufferInfo)
            .build(globalDescriptorSets[i]);
    }

    // Create a simple render system for rendering game objects with the global descriptor set layout
    SimpleRenderSystem simpleRenderSystem{
        device,
        renderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout(),
        textureSetLayout->getDescriptorSetLayout()};

    // Create a point light system for rendering point lights
    PointLightSystem pointLightSystem{
        device,
        renderer.getSwapChainRenderPass(),
        globalSetLayout->getDescriptorSetLayout()};

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForVulkan(window.getGLFWwindow(), true);

    ImGui_ImplVulkan_InitInfo imguiInitInfo{};
    imguiInitInfo.ApiVersion = VK_API_VERSION_1_0;
    imguiInitInfo.Instance = device.getInstance();
    imguiInitInfo.PhysicalDevice = device.physicalDeviceHandle();
    imguiInitInfo.Device = device.device();
    imguiInitInfo.QueueFamily = device.findPhysicalQueueFamilies().graphicsFamily;
    imguiInitInfo.Queue = device.graphicsQueue();
    imguiInitInfo.DescriptorPoolSize = 100;
    imguiInitInfo.MinImageCount = SwapChain::MAX_FRAMES_IN_FLIGHT;
    imguiInitInfo.ImageCount = renderer.getImageCount();
    imguiInitInfo.PipelineInfoMain.RenderPass = renderer.getSwapChainRenderPass();
    imguiInitInfo.PipelineInfoMain.Subpass = 0;
    imguiInitInfo.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    if (!ImGui_ImplVulkan_Init(&imguiInitInfo))
        throw std::runtime_error("failed to initialize Dear ImGui Vulkan backend!");
    imguiInitialized = true;

    // Create a camera and a viewer object for controlling the camera's position and orientation
    Camera camera{};
    auto viewerObject = GameObject::createGameObject();
    viewerObject.transform.translation.z = -2.5f;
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

        ImGui_ImplVulkan_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        const glm::vec3 cameraPosition = camera.getPosition();
        ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_Always);
        ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text(
            "Camera position: (%.2f, %.2f, %.2f)",
            cameraPosition.x,
            cameraPosition.y,
            cameraPosition.z);
        ImGui::End();

        // Set the camera's projection matrix to a perspective projection with a field of view of 50 degrees, the aspect ratio of the renderer, and near/far clipping planes
        float aspect = renderer.getAspectRatio();
        camera.setPerspectiveProjection(glm::radians(50.f), aspect, 0.1f, 10.f);

        if (auto commandBuffer = renderer.beginFrame())
        {
            int frameIndex = renderer.getFrameIndex();
            FrameInfo frameInfo{
                frameIndex,
                frameTime,
                commandBuffer,
                camera,
                globalDescriptorSets[frameIndex],
                gameObjects};

            // Update
            GlobalUbo ubo{};
            ubo.projection = camera.getProjection();
            ubo.view = camera.getView();
            ubo.inverseView = camera.getInverseView();
            pointLightSystem.update(frameInfo, ubo);
            uboBuffers[frameIndex]->writeToBuffer(&ubo);
            uboBuffers[frameIndex]->flush();

            // Render
            renderer.beginSwapChainRenderPass(commandBuffer);

            // Order here matters
            simpleRenderSystem.renderGameObjects(frameInfo);
            pointLightSystem.render(frameInfo);
            ImGui::Render();
            ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), commandBuffer);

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
    auto defaultAlbedo = std::make_shared<Texture>(device, "");
    auto defaultNormal = std::make_shared<Texture>(
        device, "", VK_FORMAT_R8G8B8A8_UNORM, std::array<unsigned char, 4>{128, 128, 255, 255});
    auto defaultMap = std::make_shared<Texture>(
        device, "", VK_FORMAT_R8G8B8A8_UNORM, std::array<unsigned char, 4>{255, 255, 255, 255});
    std::array<std::shared_ptr<Texture>, 6> defaultTextures{
        defaultAlbedo, defaultNormal, defaultMap, defaultMap, defaultMap, defaultMap};
    std::array<VkDescriptorImageInfo, 6> defaultTextureInfos{};
    for (size_t i = 0; i < defaultTextureInfos.size(); ++i)
        defaultTextureInfos[i] = defaultTextures[i]->descriptorInfo();
    VkDescriptorSet defaultTextureDescriptorSet = VK_NULL_HANDLE;
    auto defaultWriter = DescriptorWriter(*textureSetLayout, *globalPool);
    for (uint32_t i = 0; i < defaultTextureInfos.size(); ++i)
        defaultWriter.writeImage(i, &defaultTextureInfos[i]);
    if (!defaultWriter.build(defaultTextureDescriptorSet))
        throw std::runtime_error("failed to allocate default texture descriptor set!");

    std::shared_ptr<Model> model = Model::createModelFromFile(device, "models/testing/flat_vase.obj");
    auto flatVase = GameObject::createGameObject();
    flatVase.model = model;
    flatVase.textures = defaultTextures;
    flatVase.textureDescriptorSet = defaultTextureDescriptorSet;
    flatVase.transform.translation = {-.5f, .5f, 0.f};
    flatVase.transform.scale = {3.f, 1.5f, 3.f};
    gameObjects.emplace(flatVase.getId(), std::move(flatVase));

    // Smooth vase
    model = Model::createModelFromFile(device, "models/testing/smooth_vase.obj");
    auto smoothVase = GameObject::createGameObject();
    smoothVase.model = model;
    smoothVase.textures = defaultTextures;
    smoothVase.textureDescriptorSet = defaultTextureDescriptorSet;
    smoothVase.transform.translation = {.5f, .5f, 0.f};
    smoothVase.transform.scale = {3.f, 1.5f, 3.f};
    gameObjects.emplace(smoothVase.getId(), std::move(smoothVase));

    // Robot Copernicus
    model = Model::createModelFromFile(device, "models/robot-copernicus/source/low.zip/low.obj");
    auto robot = GameObject::createGameObject();
    robot.model = model;
    const std::string texturePath = "models/robot-copernicus/textures/";
    robot.textures = {
        std::make_shared<Texture>(device, texturePath + "4k_albedo.jpg"),
        std::make_shared<Texture>(device, texturePath + "4k_Normal.jpg", VK_FORMAT_R8G8B8A8_UNORM),
        std::make_shared<Texture>(device, texturePath + "4k_Specular.jpg", VK_FORMAT_R8G8B8A8_UNORM),
        std::make_shared<Texture>(device, texturePath + "4k_Gloss.jpg", VK_FORMAT_R8G8B8A8_UNORM),
        std::make_shared<Texture>(device, texturePath + "4k_AO_01.jpg", VK_FORMAT_R8G8B8A8_UNORM),
        std::make_shared<Texture>(device, texturePath + "AO_global.jpg", VK_FORMAT_R8G8B8A8_UNORM)};
    std::array<VkDescriptorImageInfo, 6> robotTextureInfos{};
    for (size_t i = 0; i < robotTextureInfos.size(); ++i)
        robotTextureInfos[i] = robot.textures[i]->descriptorInfo();
    auto robotWriter = DescriptorWriter(*textureSetLayout, *globalPool);
    for (uint32_t i = 0; i < robotTextureInfos.size(); ++i)
        robotWriter.writeImage(i, &robotTextureInfos[i]);
    if (!robotWriter.build(robot.textureDescriptorSet))
        throw std::runtime_error("failed to allocate robot texture descriptor set!");
    robot.transform.translation = {0.f, 0.5f, 1.f};
    robot.transform.rotation = {glm::radians(180.f), 45.f, .0f};
    robot.transform.scale = glm::vec3{0.5f};
    gameObjects.emplace(robot.getId(), std::move(robot));

    // Floor
    model = Model::createModelFromFile(device, "models/testing/quad.obj");
    auto floor = GameObject::createGameObject();
    floor.model = model;
    floor.textures = defaultTextures;
    floor.textureDescriptorSet = defaultTextureDescriptorSet;
    floor.transform.translation = {0.f, 0.5f, 0.f};
    floor.transform.scale = {3.f, 1.f, 3.f};
    gameObjects.emplace(floor.getId(), std::move(floor));

    // Point lights
    std::vector<glm::vec3> lightColors{
        {1.f, .1f, .1f},
        {.1f, .1f, 1.f},
        {.1f, 1.f, .1f},
        {1.f, 1.f, .1f},
        {.1f, 1.f, 1.f},
        {1.f, 1.f, 1.f}
    };

    for (int i = 0; i < lightColors.size(); i++)
    {
        auto pointLight = GameObject::makePointLight(0.75f);
        pointLight.color = lightColors[i];

        auto rotateLight = glm::rotate(
            glm::mat4(1.f),
            (i * glm::two_pi<float>()) / lightColors.size(),
            {0.f, -1.f, 0.f});
        
        pointLight.transform.translation = glm::vec3(rotateLight * glm::vec4(-1.f, -1.f, -1.f, 1.f));
        
        gameObjects.emplace(pointLight.getId(), std::move(pointLight));
    }
}
