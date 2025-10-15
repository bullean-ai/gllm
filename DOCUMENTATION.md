# 3D Game Engine Documentation

## Overview
This is a comprehensive 3D game engine built in C++ using OpenGL for rendering, GLFW for window management, and GLEW for OpenGL extensions. The engine follows an Entity-Component-System (ECS) architecture for optimal performance and flexibility.

## Architecture

### Core Systems
- **Engine Core**: Manages the main game loop, initialization, and shutdown
- **Graphics System**: Handles rendering, shaders, meshes, and camera
- **Input System**: Manages keyboard and mouse input
- **ECS System**: Entity-Component-System for game object management
- **Audio System**: Basic audio functionality (placeholder)
- **Math Library**: Vector, matrix, and quaternion operations
- **Utilities**: Timer, logger, resource management

### Folder Structure
```
include/          - Header files
├── Core/         - Engine core
├── Graphics/     - Rendering components
├── Input/        - Input handling
├── ECS/          - Entity-Component-System
├── Math/         - Mathematical operations
├── Utils/        - Utility classes
├── Audio/        - Audio components
└── Game/         - Game-specific components

src/              - Source files
├── core/
├── graphics/
├── input/
├── ecs/
├── math/
├── utils/
├── audio/
└── game/
```

## Getting Started

### Dependencies
- OpenGL (3.3 or higher)
- GLFW 3.3
- GLEW 2.1
- CMake 3.20 or higher

### Building
```bash
mkdir build
cd build
cmake ..
make
```

### Basic Usage
```cpp
#include "GameEngine.h"

int main() {
    Engine::Engine engine;
    
    if (engine.Initialize()) {
        engine.Run();
    }
    
    return 0;
}
```

## Systems Documentation

### Graphics System
The graphics system provides:
- Window management via GLFW
- OpenGL context management
- Shader loading and compilation
- Mesh rendering with vertex/index buffers
- Camera system with perspective/orthographic projections
- Basic 3D primitives (cube, sphere, plane, quad)

### Input System
The input system handles:
- Keyboard input with state tracking (pressed, held, released)
- Mouse input with position, buttons, and wheel
- Input callbacks automatically registered with GLFW

### ECS System
The ECS system consists of:
- EntityManager: Manages entity creation/destruction
- ComponentManager: Stores components by type
- SystemManager: Processes entities based on component signatures
- Predefined components: Transform, Mesh, Camera
- Predefined systems: Render, Transform, Movement

### Math Library
Provides:
- Vector2, Vector3, Vector4 with common operations
- Matrix4 with transformation matrices
- Quaternion for rotations
- All operations with proper const-correctness

### Audio System
Basic audio system with:
- Sound class for individual audio clips
- AudioManager for sound management
- (Placeholder implementation - requires integration with OpenAL/FMOD)

## Game Object System
The GameObject class integrates various components:
- Transform (position, rotation, scale)
- Rendering components (mesh, texture, shader)
- Update and render methods
- Model matrix calculation

## Best Practices
- Use the ECS system for most game objects
- Keep components data-focused
- Systems should operate on entity signatures
- Use the logger for debugging and error reporting
- Implement proper resource management
- Handle errors gracefully with exceptions

## Contributing
- Follow the existing code style
- Add documentation for new features
- Write error handling for edge cases
- Keep the architecture modular and extensible