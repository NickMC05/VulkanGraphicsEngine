#pragma once
#include "model.h"
#include "texture.h"
#include <glm/gtc/matrix_transform.hpp>
#include <array>
#include <memory>
#include <unordered_map>

struct TransformComponent
{
    // 3D transformation properties for a game object
    glm::vec3 translation{};
    glm::vec3 scale{1.f, 1.f, 1.f};
    glm::vec3 rotation{};

    glm::mat4 mat4();
    glm::mat3 normalMatrix();
};

struct PointLightComponent
{
    float lightIntensity = 1.f;
};

class GameObject
{
    public:

        // Type alias for the unique identifier of a GameObject and a map to store GameObjects by their IDs
        using id_t = unsigned int;
        using Map = std::unordered_map<id_t, GameObject>;

        // Static method to create a new GameObject with a unique identifier
        static GameObject createGameObject()
        {
            static id_t currentId = 0;
            return GameObject{currentId++};
        }

        static GameObject makePointLight(
            float intensity = 10.f,
            float radius = 0.1f,
            glm::vec3 color = glm::vec3{1.f});

        // Delete copy constructor and copy assignment operator to prevent copying of GameObject instances
        GameObject(const GameObject &) = delete;
        GameObject &operator=(const GameObject &) = delete;
        GameObject(GameObject &&) = default;
        GameObject &operator=(GameObject &&) = default;

        // Method to retrieve the unique identifier of the GameObject
        id_t getId() { return id; }

        // Public member variables for the GameObject's color, transformation, and optional components
        glm::vec3 color{};
        TransformComponent transform{};

        // Optional pointer components
        std::shared_ptr<Model> model{};
        std::array<std::shared_ptr<Texture>, 6> textures{};
        VkDescriptorSet textureDescriptorSet = VK_NULL_HANDLE;
        std::unique_ptr<PointLightComponent> pointLight = nullptr;

    private:

        // Private constructor to initialize a GameObject with a unique identifier
        GameObject(id_t objId) : id{objId} {}

        id_t id;
};
