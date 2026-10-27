#pragma once
#include "model.h"
#include <glm/gtc/matrix_transform.hpp>
#include <memory>

struct TransformComponent
{
    // 3D transformation properties for a game object
    glm::vec3 translation{};
    glm::vec3 scale{1.f, 1.f, 1.f};
    glm::vec3 rotation{};

    // Matrix corrsponds to Translate * Ry * Rx * Rz * Scale
    // Rotations correspond to Tait-bryan angles of Y(1), X(2), Z(3)
    glm::mat4 mat4()
    {
        const float c3 = glm::cos(rotation.z);
        const float s3 = glm::sin(rotation.z);
        const float c2 = glm::cos(rotation.x);
        const float s2 = glm::sin(rotation.x);
        const float c1 = glm::cos(rotation.y);
        const float s1 = glm::sin(rotation.y);

        return glm::mat4{
            {
                scale.x * (c1 * c3 + s1 * s2 * s3),
                scale.x * (c2 * s3),
                scale.x * (c1 * s2 * s3 - c3 * s1),
                0.0f,
            },
            {
                scale.y * (c3 * s1 * s2 - c1 * s3),
                scale.y * (c2 * c3),
                scale.y * (c1 * c3 * s2 + s1 * s3),
                0.0f,
            },
            {
                scale.z * (c2 * s1),
                scale.z * (-s2),
                scale.z * (c1 * c2),
                0.0f,
            },
            {translation.x, translation.y, translation.z, 1.0f}
        };
    }

    // Unoptimized version of the transformation matrix calculation, using glm functions for translation, rotation, and scaling
    /*
    glm::mat4 mat4()
    {
        auto transform = glm::translate(glm::mat4{1.f}, translation);
        transform = glm::rotate(transform, rotation.y, {0.f, 1.f, 0.f});
        transform = glm::rotate(transform, rotation.x, {1.f, 0.f, 0.f});
        transform = glm::rotate(transform, rotation.z, {0.f, 0.f, 1.f});
        transform = glm::scale(transform, scale);
        return transform;
    }
    */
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
        TransformComponent transform{};

    private:

        // Private constructor to initialize a GameObject with a unique identifier
        GameObject(id_t objId) : id{objId} {}

        id_t id;
};
