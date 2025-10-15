#pragma once

#include "Math/Vector3.h"
#include "Math/Quaternion.h"
#include <string>

namespace Engine {
namespace ECS {

// Transform component
struct TransformComponent {
    Math::Vector3 position;
    Math::Vector3 rotation;
    Math::Vector3 scale;
    
    TransformComponent(
        const Math::Vector3& pos = Math::Vector3(0.0f, 0.0f, 0.0f),
        const Math::Vector3& rot = Math::Vector3(0.0f, 0.0f, 0.0f),
        const Math::Vector3& scl = Math::Vector3(1.0f, 1.0f, 1.0f)
    ) : position(pos), rotation(rot), scale(scl) {}
};

// Mesh component
struct MeshComponent {
    std::string meshId;
    
    MeshComponent(const std::string& id = "") : meshId(id) {}
};

// Camera component
struct CameraComponent {
    float fov;
    float aspectRatio;
    float nearPlane;
    float farPlane;
    
    CameraComponent(float f = 45.0f, float ar = 16.0f/9.0f, float np = 0.1f, float fp = 100.0f)
        : fov(f), aspectRatio(ar), nearPlane(np), farPlane(fp) {}
};

// Tag components
struct PlayerComponent {};
struct EnemyComponent {};
struct StaticComponent {};

} // namespace ECS
} // namespace Engine