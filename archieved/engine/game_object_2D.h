#pragma once
#include "model.h"
#include <memory>

struct Transform2dComponent
{
    // 2D transformation properties for a game object
    glm::vec2 translation{};
    glm::vec2 scale{1.f, 1.f};
    float rotation;

    // Method to compute the transformation matrix based on translation, scale, and rotation
    glm::mat2 mat2()
    {
        const float s = glm::sin(rotation);
        const float c = glm::cos(rotation);
        glm::mat2 rotMatrix{{c, s}, {-s, c}};

        glm::mat2 scaleMat{{scale.x, .0f}, {.0f, scale.y}};
        return rotMatrix * scaleMat;
    }
};

struct RigidBody2dComponent
{
    glm::vec2 velocity;
    float mass{1.0f};
};

class GameObject
{
    public:

        // Type alias for the unique identifier of a GameObject
        using id_t = unsigned int;

        // Static method to create a new GameObject with a unique identifier
        static GameObject createGameObject()
        {
            static id_t currentId = 0;
            return GameObject{currentId++};
        }

        // Delete copy constructor and copy assignment operator to prevent copying of GameObject instances
        GameObject(const GameObject &) = delete;
        GameObject &operator=(const GameObject &) = delete;
        GameObject(GameObject &&) = default;
        GameObject &operator=(GameObject &&) = default;

        // Method to retrieve the unique identifier of the GameObject
        id_t getId() { return id; }

        // Public member variables for the GameObject
        std::shared_ptr<Model> model{};
        glm::vec3 color{};
        Transform2dComponent transform2d{};
        RigidBody2dComponent rigidBody2d{};

    private:

        // Private constructor to initialize a GameObject with a unique identifier
        GameObject(id_t objId) : id{objId} {}

        id_t id;
};
