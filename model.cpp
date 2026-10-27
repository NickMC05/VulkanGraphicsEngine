#include "model.h"
#include "utils.h"
#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>
#include <cassert>
#include <cstring>
#include <iostream>
#include <unordered_map>

namespace std
{
    // Specialization of std::hash for the Model::Vertex structure to enable hashing of vertices
    template <>
    struct hash<Model::Vertex>
    {
        size_t operator()(Model::Vertex const &vertex) const
        {
            size_t seed = 0;
            hashCombine(seed, vertex.position, vertex.color, vertex.normal, vertex.uv);
            return seed;
        }
    };
}

Model::Model(Device &device, const Model::Builder &builder) : device{device}
{
    createVertexBuffers(builder.vertices);
    createIndexBuffers(builder.indices);
}

Model::~Model() {}

void Model::createVertexBuffers(const std::vector<Vertex> &vertices)
{
    // Ensure that the vertex count is at least 3 to form a triangle
    vertexCount = static_cast<uint32_t>(vertices.size());
    assert(vertexCount >= 3 && "Vertex count must be at least 3");

    // Calculate the size of the vertex buffer in bytes and the size of a single vertex
    VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;
    uint32_t vertexSize = sizeof(vertices[0]);

    // Create a staging buffer to temporarily hold the vertex data before transferring it to the GPU
    Buffer stagingBuffer(
        device,
        vertexSize,
        vertexCount,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    // Map the staging buffer memory and copy the vertex data into it
    stagingBuffer.map();
    stagingBuffer.writeToBuffer((void *)vertices.data());

    // Create the actual vertex buffer on the GPU with device local memory
    vertexBuffer = std::make_unique<Buffer>(
        device,
        vertexSize,
        vertexCount,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
    );

    // Copy the vertex data from the staging buffer to the vertex buffer on the GPU
    device.copyBuffer(stagingBuffer.getBuffer(), vertexBuffer->getBuffer(), bufferSize);
}

void Model::createIndexBuffers(const std::vector<uint32_t> &indices)
{
    // Set the index count and determine if an index buffer is needed based on the size of the indices vector
    indexCount = static_cast<uint32_t>(indices.size());
    hasIndexBuffer = indexCount > 0;

    if (!hasIndexBuffer)
        return;

    // Calculate the size of the index buffer in bytes and the size of a single index
    VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;
    uint32_t indexSize = sizeof(indices[0]);

    // Create a staging buffer to temporarily hold the index data before transferring it to the GPU
    Buffer stagingBuffer(
        device,
        indexSize,
        indexCount,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    // Map the staging buffer memory and copy the index data into it
    stagingBuffer.map();
    stagingBuffer.writeToBuffer((void *)indices.data());

    // Create the actual index buffer on the GPU with device local memory
    indexBuffer = std::make_unique<Buffer>(
        device,
        indexSize,
        indexCount,
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
    );

    // Copy the index data from the staging buffer to the index buffer on the GPU
    device.copyBuffer(stagingBuffer.getBuffer(), indexBuffer->getBuffer(), bufferSize);
}

std::unique_ptr<Model> Model::createModelFromFile(Device &device, const std::string &filepath)
{
    Builder builder{};
    builder.loadModel(filepath);
    std::cout << "Vertex count: " << builder.vertices.size() << std::endl;
    return std::make_unique<Model>(device, builder);
}

void Model::bind(VkCommandBuffer commandBuffer)
{
    // Bind the vertex buffer to the command buffer for rendering
    VkBuffer buffers[] = {vertexBuffer->getBuffer()};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);

    // If an index buffer is present, bind it to the command buffer for indexed drawing
    if (hasIndexBuffer)
        vkCmdBindIndexBuffer(commandBuffer, indexBuffer->getBuffer(), 0, VK_INDEX_TYPE_UINT32);
}

void Model::draw(VkCommandBuffer commandBuffer)
{
    // Draw the model using either indexed drawing or non-indexed drawing based on whether an index buffer is present
    if (hasIndexBuffer)
        vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0, 0, 0);
    else
        vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
}

std::vector<VkVertexInputBindingDescription> Model::Vertex::getBindingDescriptions()
{
    // Define the binding description for the vertex input, specifying the binding index, stride, and input rate
    std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
    bindingDescriptions[0].binding = 0;
    bindingDescriptions[0].stride = sizeof(Vertex);
    bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescriptions;
}

std::vector<VkVertexInputAttributeDescription> Model::Vertex::getAttributeDescriptions()
{
    // Define the attribute descriptions for the vertex input, specifying the location, binding index, format, and offset for each vertex attribute
    std::vector<VkVertexInputAttributeDescription> attributeDescriptions{};
    attributeDescriptions.push_back({0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, position)});
    attributeDescriptions.push_back({1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, color)});
    attributeDescriptions.push_back({2, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, normal)});
    attributeDescriptions.push_back({3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv)});
    return attributeDescriptions;
}

void Model::Builder::loadModel(const std::string &filepath)
{
    // Load the model data from an OBJ file using the tinyobjloader library
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    // Load the OBJ file and check for errors or warnings
    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filepath.c_str()))
        throw std::runtime_error(warn + err);

    // Clear the vertices and indices vectors to prepare for loading new data
    vertices.clear();
    indices.clear();

    // Use an unordered map to keep track of unique vertices and their corresponding indices
    std::unordered_map<Vertex, uint32_t> uniqueVertices{};
    for (const auto &shape : shapes)
    {
        for (const auto &index : shape.mesh.indices)
        {
            // Create a Vertex object and populate its attributes based on the loaded OBJ data
            Vertex vertex{};

            // Set the vertex position and color if they are available in the OBJ file
            if (index.vertex_index >= 0)
            {
                vertex.position = {
                    attrib.vertices[3 * index.vertex_index + 0],
                    attrib.vertices[3 * index.vertex_index + 1],
                    attrib.vertices[3 * index.vertex_index + 2],
                };

                vertex.color = {
                    attrib.colors[3 * index.vertex_index + 0],
                    attrib.colors[3 * index.vertex_index + 1],
                    attrib.colors[3 * index.vertex_index + 2],
                };
            }

            // Set the vertex normal and texture coordinates if they are available in the OBJ file
            if (index.normal_index >= 0)
            {
                vertex.normal = {
                    attrib.normals[3 * index.normal_index + 0],
                    attrib.normals[3 * index.normal_index + 1],
                    attrib.normals[3 * index.normal_index + 2],
                };
            }

            // Set the vertex texture coordinates if they are available in the OBJ file
            if (index.texcoord_index >= 0)
            {
                vertex.uv = {
                    attrib.texcoords[2 * index.texcoord_index + 0],
                    attrib.texcoords[2 * index.texcoord_index + 1],
                };
            }

            // Check if the vertex is unique and add it to the vertices vector if it is
            if (uniqueVertices.count(vertex) == 0)
            {
                uniqueVertices[vertex] = static_cast<uint32_t>(vertices.size());
                vertices.push_back(vertex);
            }

            // Add the index of the unique vertex to the indices vector
            indices.push_back(uniqueVertices[vertex]);
        }
    }
}
