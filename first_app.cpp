#include "first_app.h"
#include <array>
#include <stdexcept>

FirstApp::FirstApp()
{
    loadModels();
    createPipelineLayout();
    createPipeline();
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
        { {  0.0f, -0.5f }, { 1.0f, 0.0f, 0.0f } },
        { {  0.5f,  0.5f }, { 0.0f, 1.0f, 0.0f } },
        { { -0.5f,  0.5f }, { 0.0f, 0.0f, 1.0f } }};

    // Create a model using the defined vertices and the device
    model = std::make_unique<Model>(Device, vertices);
}

void FirstApp::createPipelineLayout()
{
    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 0;
    pipelineLayoutInfo.pSetLayouts = nullptr;
    pipelineLayoutInfo.pushConstantRangeCount = 0;
    pipelineLayoutInfo.pPushConstantRanges = nullptr;

    if (vkCreatePipelineLayout(Device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        throw std::runtime_error("failed to create pipeline layout!");
}

void FirstApp::createPipeline()
{
    // Create a default pipeline configuration info object and set the render pass and pipeline layout
    auto pipelineConfig = Pipeline::defaultPipelineConfigInfo(SwapChain.width(), SwapChain.height());
    pipelineConfig.renderPass = SwapChain.getRenderPass();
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
    commandBuffers.resize(SwapChain.imageCount());

    // Allocate command buffers from the device's command pool
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = Device.getCommandPool();
    allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

    if (vkAllocateCommandBuffers(Device.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS)
        throw std::runtime_error("failed to allocate command buffers!");

    // Record commands for each command buffer
    for (int i = 0; i < commandBuffers.size(); i++)
    {
        // Begin recording commands into the command buffer
        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

        if (vkBeginCommandBuffer(commandBuffers[i], &beginInfo) != VK_SUCCESS)
            throw std::runtime_error("failed to begin recording command buffer!");

        // Set up the render pass begin info structure for the current command buffer
        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = SwapChain.getRenderPass();
        renderPassInfo.framebuffer = SwapChain.getFrameBuffer(i);

        // Set the render area to cover the entire swap chain extent
        renderPassInfo.renderArea.offset = {0, 0};
        renderPassInfo.renderArea.extent = SwapChain.getSwapChainExtent();

        // Define clear values for the color and depth attachments
        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {0.1f, 0.1f, 0.1f, 1.0f};
        clearValues[1].depthStencil = {1.0f, 0};
        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();

        // Begin the render pass and bind the graphics pipeline
        vkCmdBeginRenderPass(commandBuffers[i], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

        // Bind the graphics pipeline and draw the model
        pipeline->bind(commandBuffers[i]);
        model->bind(commandBuffers[i]);
        model->draw(commandBuffers[i]);

        // End the render pass and finish recording commands into the command buffer
        vkCmdEndRenderPass(commandBuffers[i]);
        if (vkEndCommandBuffer(commandBuffers[i]) != VK_SUCCESS)
            throw std::runtime_error("failed to record command buffer!");
    }
}

void FirstApp::drawFrame()
{
    // Acquire the next available image from the swap chain and submit the recorded command buffer for rendering
    uint32_t imageIndex;
    auto result = SwapChain.acquireNextImage(&imageIndex);

    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
        throw std::runtime_error("failed to acquire swap chain image!");

    // Submit the command buffer for rendering and present the rendered image to the swap chain
    result = SwapChain.submitCommandBuffers(&commandBuffers[imageIndex], &imageIndex);
    if (result != VK_SUCCESS)
        throw std::runtime_error("failed to present swap chain image!");
}
