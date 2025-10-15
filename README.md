# 3D Game Engine

A cross-platform 3D game engine built with C++ and supporting both OpenGL and Metal rendering APIs.

## Features

- Cross-platform rendering (OpenGL on Windows/Linux, Metal on macOS)
- Entity-Component-System (ECS) architecture
- Math library with vectors, matrices, and quaternions
- Input handling (keyboard and mouse)
- Camera system with perspective projection
- 3D primitives (cube, sphere, plane, quad)
- Audio system (placeholder implementation)
- Resource management
- Error handling and logging

## Dependencies

### Windows Requirements
- CMake 3.20 or higher
- Visual Studio 2019 or later (with C++ build tools)
- vcpkg package manager
- Required libraries via vcpkg:
  - glfw3
  - glew
  - OpenGL

### macOS Requirements
- Xcode Command Line Tools
- CMake 3.20 or higher
- Metal (built into macOS)

## Building Instructions

### Windows

1. **Install Dependencies**

   ```bash
   # Install vcpkg (if not already installed)
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg integrate install
   ```

2. **Install Required Libraries**

   ```bash
   .\vcpkg install glfw3:x64-windows glew:x64-windows
   ```

3. **Clone and Build**

   ```bash
   git clone <repository-url>
   cd 3d-game-engine
   mkdir build
   cd build
   
   # Configure with vcpkg toolchain
   cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
   
   # Build the project
   cmake --build . --config Release
   ```

4. **Run the Application**

   ```bash
   # Copy required DLLs to the executable directory
   cd bin/Release
   # Copy glew32.dll, glfw3.dll from vcpkg installed directory
   
   # Copy shaders directory to the same location as the executable
   cp -r ../../shaders ./
   
   # Run the application
   ./GameEngine.exe
   ```

### macOS

1. **Install Dependencies**

   ```bash
   # Install CMake via Homebrew (if not already installed)
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   brew install cmake
   ```

2. **Clone and Build with OpenGL (default)**

   ```bash
   git clone <repository-url>
   cd 3d-game-engine
   mkdir build
   cd build
   
   # Configure the project
   cmake ..
   
   # Build the project
   cmake --build . --config Release
   ```

3. **Build with Metal Support (Automatic on macOS)**

   The GraphicsManager will automatically select Metal on Apple platforms.

   ```bash
   # Configure for Metal (though it's automatic on macOS)
   cmake .. -DGRAPHICS_API=Metal
   
   # Build the project
   cmake --build . --config Release
   ```

4. **Run the Application**

   ```bash
   # Copy shaders directory
   cp -r ../shaders ./bin/
   
   # Run the application
   ./bin/GameEngine
   ```

## Project Structure

```
3d-game-engine/
├── ARCHITECTURE.md
├── CMakeLists.txt
├── DOCUMENTATION.md
├── README.md
├── build/              # Build artifacts
├── include/            # Header files
│   ├── Audio/
│   ├── Core/
│   ├── ECS/
│   ├── Game/
│   ├── Graphics/
│   ├── Input/
│   ├── Math/
│   └── Utils/
├── libs/               # External libraries
├── shaders/
│   ├── metal/          # Metal shader files (.metal)
│   └── basic.vert      # OpenGL vertex shader
│   └── basic.frag      # OpenGL fragment shader
└── src/                # Source files
    ├── audio/
    ├── core/
    ├── ecs/
    ├── game/
    ├── graphics/
    ├── input/
    ├── math/
    └── utils/
```

## Metal Shaders

The engine includes the following Metal shader files in the `shaders/metal/` directory:

- `basic.metal`: Basic Phong lighting implementation
- `phong.metal`: Enhanced Phong lighting with specular highlights

These shaders implement:
- Vertex transformation (model, view, projection matrices)
- Normal matrix transformation for lighting
- Ambient, diffuse, and specular lighting calculations
- Texture coordinate passing

## Cross-Platform Graphics API

The engine uses a GraphicsManager abstraction that automatically selects the appropriate rendering API:
- **Windows/Linux**: OpenGL
- **macOS**: Metal (with OpenGL fallback)

You can also manually specify the graphics API when initializing the GraphicsManager:

```cpp
GraphicsManager gfxManager;
gfxManager.Initialize(GraphicsAPI::Auto, windowHandle, width, height);
```

## Architecture

The engine follows an Entity-Component-System (ECS) architecture:
- **Core**: Main engine loop and management
- **Graphics**: Rendering pipeline and shaders (with Metal/OpenGL support)
- **Input**: Keyboard and mouse handling
- **ECS**: Entity-Component-System for game objects
- **Math**: Mathematical operations
- **Utils**: Helper classes and functions

## Running on Different Platforms

The application will automatically adapt to the platform it's running on:

- On **Windows**: Uses OpenGL renderer
- On **macOS**: Prefers Metal renderer (with OpenGL fallback)
- On **Linux**: Uses OpenGL renderer

## Troubleshooting

### Windows
- Make sure all required DLLs (glfw3.dll, glew32.dll) are in the same directory as the executable
- Ensure the shaders directory is in the same location as the executable
- Check that vcpkg toolchain is properly configured

### macOS
- Ensure Xcode Command Line Tools are installed: `xcode-select --install`
- The Metal API is built into macOS, so no additional installation is required

## License

MIT License - see the LICENSE file for details.