#pragma once

#include "ECS.h"
#include "Components.h"
#include "Graphics/Renderer.h"
#include <memory>

namespace Engine {
namespace ECS {

// Render system
class RenderSystem {
public:
    void Update(float deltaTime, Renderer* renderer);
    
private:
    void RenderMeshes(Renderer* renderer);
};

// Transform system
class TransformSystem {
public:
    void Update(float deltaTime);
    
private:
    void UpdateTransforms();
};

// Movement system (for physics/motion)
class MovementSystem {
public:
    void Update(float deltaTime);
    
private:
    void ProcessMovements();
};

// Input system that works with ECS
class InputSystem {
public:
    void Update(float deltaTime);
    
private:
    void ProcessInput();
};

} // namespace ECS
} // namespace Engine