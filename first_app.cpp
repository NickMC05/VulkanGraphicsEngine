#include "first_app.h"
#include <array>
#include <stdexcept>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

// Push constant data structure for passing data to shaders
struct SimplePushConstantData
{
    glm::vec2 offset;
    alignas(16) glm::vec3 color;
};

FirstApp::FirstApp()
{
    loadModels();
    createPipelineLayout();
    recreateSwapChain();
    createCommandBuffers();
}

FirstApp::~FirstApp()
{
    vkDestroyPipelineLayout(Device.device(), pipelineLayout, nullptr);
}

void FirstApp::run()
{
    while (!Window.shouldClose())
    {
        // Poll for window events (e.g., keyboard, mouse, etc.)
        glfwPollEvents();

        // Render a frame
        drawFrame();
    }

    // Wait for the device to finish all operations before exiting
    vkDeviceWaitIdle(Device.device());
}

void FirstApp::loadModels()
{
    std::vector<Model::Vertex> vertices{
        {{0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
        {{0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}}};

    // Create a model using the defined vertices and the device
    model = std::make_unique<Model>(Device, vertices);
}

void FirstApp::createPipelineLayout()
{
    // Define a push constant range for passing data to shaders
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(SimplePushConstantData);

    // Set up the pipeline layout create info structure
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

    if (vkCreatePipelineLayout(Device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        throw std::runtime_error("failed to create pipeline layout!");
}

void FirstApp::createPipeline()
{
    // Set up the pipeline configuration info with default values
    PipelineConfigInfo pipelineConfig{};
    Pipeline::defaultPipelineConfigInfo(pipelineConfig);
    pipelineConfig.renderPass = swapChain->getRenderPass();
    pipelineConfig.pipelineLayout = pipelineLayout;

    // Create a graphics pipeline
    pipeline = std::make_unique<Pipeline>(
        Device,
        "shaders/simple_shader.vert.spv",
        "shaders/simple_shader.frag.spv",
        pipelineConfig);
}

void FirstApp::createCommandBuffers()
{
    // Resize the command buffers vector to match the number of swap chain images
    commandBuffers.resize(swapChain->imageCount());

    // Allocate command buffers from the device's command pool
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = Device.getCommandPool();
    allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

    if (vkAllocateCommandBuffers(Device.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS)
        throw std::runtime_error("failed to allocate command buffers!");
}

void FirstApp::freeCommandBuffers()
{
    vkFreeCommandBuffers(
        Device.device(),
        Device.getCommandPool(),
        static_cast<uint32_t>(commandBuffers.size()),
        commandBuffers.data());

    commandBuffers.clear();
}

void FirstApp::recreateSwapChain()
{
    // Check if the window is minimized (width or height is zero) and wait for events until it is not minimized
    auto extent = Window.getExtent();
    while (extent.width == 0 || extent.height == 0)
    {
        extent = Window.getExtent();
        glfwWaitEvents();
    }
    vkDeviceWaitIdle(Device.device());

    // Create a new swap chain or recreate the existing one based on the current window extent
    if (swapChain == nullptr)
    {
        swapChain = std::make_unique<SwapChain>(Device, extent);
    }
    else
    {
        swapChain = std::make_unique<SwapChain>(Device, extent, std::move(swapChain));
        if (swapChain->imageCount() != commandBuffers.size())
        {
            freeCommandBuffers();
            createCommandBuffers();
        }
    }

    // If render pass compatible do nothing, else create new pipeline
    createPipeline();
}

void FirstApp::recordCommandBuffer(int imageIndex)
{
    // Record commands into the command buffer for rendering a frame
    static int frame = 30;
    frame = (frame + 1) % 100;

    // Begin recording commands into the command buffer
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(commandBuffers[imageIndex], &beginInfo) != VK_SUCCESS)
        throw std::runtime_error("failed to begin recording command buffer!");

    // Set up the render pass begin info structure for the current command buffer
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = swapChain->getRenderPass();
    renderPassInfo.framebuffer = swapChain->getFrameBuffer(imageIndex);

    // Set the render area to cover the entire swap chain extent
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = swapChain->getSwapChainExtent();

    // Define clear values for the color and depth attachments
    std::array<VkClearValue, 2> clearValues{};
    clearValues[0].color = {0.01f, 0.01f, 0.01f, 1.0f};
    clearValues[1].depthStencil = {1.0f, 0};
    renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
    renderPassInfo.pClearValues = clearValues.data();

    // Begin the render pass and bind the graphics pipeline
    vkCmdBeginRenderPass(commandBuffers[imageIndex], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    // Set up the viewport and scissor for the current command buffer
    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(swapChain->getSwapChainExtent().width);
    viewport.height = static_cast<float>(swapChain->getSwapChainExtent().height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    VkRect2D scissor{{0, 0}, swapChain->getSwapChainExtent()};

    // Set the viewport and scissor for the command buffer
    vkCmdSetViewport(commandBuffers[imageIndex], 0, 1, &viewport);
    vkCmdSetScissor(commandBuffers[imageIndex], 0, 1, &scissor);

    // Bind the graphics pipeline
    pipeline->bind(commandBuffers[imageIndex]);
    model->bind(commandBuffers[imageIndex]);

    // Loop to draw multiple instances of the model with different offsets and colors
    for (int j = 0; j < 4; j++)
    {
        // Set the offset and color for the current instance of the model using push constants
        SimplePushConstantData push{};
        push.offset = {-0.5f + frame * 0.02f, -0.4f + j * 0.25f};
        push.color = {0.0f, 0.0f, 0.2f + 0.2f * j};

        // Push the constant data to the shaders for the current command buffer
        vkCmdPushConstants(
            commandBuffers[imageIndex],
            pipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(SimplePushConstantData),
            &push);
        
        // Draw the model using the command buffer
        model->draw(commandBuffers[imageIndex]);
    }

    // End the render pass and finish recording commands into the command buffer
    vkCmdEndRenderPass(commandBuffers[imageIndex]);
    if (vkEndCommandBuffer(commandBuffers[imageIndex]) != VK_SUCCESS)
        throw std::runtime_error("failed to record command buffer!");
}

void FirstApp::drawFrame()
{
    // Acquire the next available image from the swap chain for rendering
    uint32_t imageIndex;
    auto result = swapChain->acquireNextImage(&imageIndex);

    // If the swap chain is out of date (e.g., window resized), recreate it and return
    if (result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        recreateSwapChain();
        return;
    }

    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
        throw std::runtime_error("failed to acquire swap chain image!");

    // Record commands into the command buffer for the acquired image
    recordCommandBuffer(imageIndex);

    // Submit the command buffer for rendering and present the rendered image
    result = swapChain->submitCommandBuffers(&commandBuffers[imageIndex], &imageIndex);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || Window.wasWindowResized())
    {
        Window.resetWindowResizedFlag();
        recreateSwapChain();
        return;
    }

    if (result != VK_SUCCESS)
        throw std::runtime_error("failed to present swap chain image!");
}
