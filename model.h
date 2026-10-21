#pragma once
#include "device.h"
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <vector>

class Model
{
    public:

        // Vertex structure representing a single vertex in the model
        struct Vertex
        {
            // Position of the vertex
            glm::vec2 position;

            // Static methods to get binding and attribute descriptions for the vertex input
            static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
            static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
        };

        // Model class constructor and destructor
        Model(Device &device, const std::vector<Vertex> &vertices);
        ~Model();
        Model(const Model &) = delete;
        Model &operator=(const Model &) = delete;

        void bind(VkCommandBuffer commandBuffer);
        void draw(VkCommandBuffer commandBuffer);

    private:

        void createVertexBuffers(const std::vector<Vertex> &vertices);

        // Reference to the device class
        Device &device;
        VkBuffer vertexBuffer;
        VkDeviceMemory vertexBufferMemory;
        uint32_t vertexCount;
};
