#pragma once
#include "buffer.h"
#include "device.h"
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <memory>
#include <vector>

class Model
{
    public:

        // Vertex structure representing a single vertex in the model
        struct Vertex
        {
            glm::vec3 position{};
            glm::vec3 color{};
            glm::vec3 normal{};
            glm::vec2 uv{};
            glm::vec3 tangent{};

            // Static methods to get binding and attribute descriptions for the vertex input
            static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
            static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

            bool operator==(const Vertex &other) const
            {
                return position == other.position
                    && color == other.color
                    && normal == other.normal
                    && uv == other.uv
                    && tangent == other.tangent;
            }
        };

        // Builder structure for constructing a model with vertices and indices
        struct Builder
        {
            std::vector<Vertex> vertices{};
            std::vector<uint32_t> indices{};

            void loadModel(const std::string &filepath);
        };

        // Model class constructor and destructor
        Model(Device &device, const Model::Builder &builder);
        ~Model();
        Model(const Model &) = delete;
        Model &operator=(const Model &) = delete;

        static std::unique_ptr<Model> createModelFromFile(Device &device, const std::string &filepath);

        void bind(VkCommandBuffer commandBuffer);
        void draw(VkCommandBuffer commandBuffer);

    private:

        void createVertexBuffers(const std::vector<Vertex> &vertices);
        void createIndexBuffers(const std::vector<uint32_t> &indices);

        // Reference to the device class
        Device &device;
        std::unique_ptr<Buffer> vertexBuffer;
        uint32_t vertexCount;

        // Index buffer and related properties
        bool hasIndexBuffer = false;
        std::unique_ptr<Buffer> indexBuffer;
        uint32_t indexCount;
};
