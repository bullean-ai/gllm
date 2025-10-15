# 3D Game Engine

A comprehensive 3D game engine built in C++ with modern OpenGL.

## Features
- OpenGL 3.3+ rendering with shader support
- Entity-Component-System (ECS) architecture
- Math library with vectors, matrices, and quaternions
- Input handling (keyboard and mouse)
- Camera system with perspective projection
- 3D primitives (cube, sphere, plane, quad)
- Audio system (placeholder implementation)
- Resource management
- Error handling and logging

## Dependencies
- OpenGL (3.3 or higher)
- GLFW 3.3
- GLEW 2.1
- CMake 3.20 or higher

## Building
```bash
# Clone the repository (if applicable)
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build .
```

On Windows with Visual Studio:
```bash
cmake -G "Visual Studio 16 2019" ..
cmake --build . --config Release
```

## Running
The engine will create a window and render a rotating cube with basic lighting.
- WASD: Move camera
- Space/Shift: Move camera up/down
- Mouse: Look around (not implemented in basic version)
- ESC: Exit

## Architecture
The engine follows a component-based architecture:
- **Core**: Main engine loop and management
- **Graphics**: Rendering pipeline and shaders
- **Input**: Keyboard and mouse handling
- **ECS**: Entity-Component-System for game objects
- **Math**: Mathematical operations
- **Utils**: Helper classes and functions

## Project Structure
```
include/          - Header files
src/              - Source files
shaders/          - GLSL shader files
build/            - Build artifacts (created during build)
CMakeLists.txt    - CMake build configuration
```

## License
MIT License - see the LICENSE file for details.