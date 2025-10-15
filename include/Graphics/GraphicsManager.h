#pragma once

#include <memory>

namespace Engine {
namespace Graphics {

// Forward declarations
class MetalRenderer;
class Renderer;  // Existing OpenGL renderer

enum class GraphicsAPI {
    Auto,       // Automatically choose based on platform
    OpenGL,     // Use OpenGL
    Metal       // Use Metal (Apple platforms only)
};

class GraphicsManager {
public:
    GraphicsManager();
    ~GraphicsManager();

    bool Initialize(GraphicsAPI api = GraphicsAPI::Auto, void* windowHandle = nullptr, int width = 800, int height = 600);
    void Shutdown();

    // Rendering functions (abstraction layer)
    void BeginFrame();
    void EndFrame();
    void Clear(float r = 0.1f, float g = 0.1f, float b = 0.1f, float a = 1.0f);

    // Resource creation functions
    void* CreateBuffer(size_t size, const void* data);
    void* CreateTexture(int width, int height, void* data);
    void* CreateShader(const std::string& vertexShader, const std::string& fragmentShader);

    // Draw functions
    void DrawIndexed(int indexCount, int instanceCount = 1, int firstIndex = 0, int vertexOffset = 0, int firstInstance = 0);

    // Utility functions
    void SetViewport(int x, int y, int width, int height);
    void SetScissorRect(int x, int y, int width, int height);

    // Getters
    GraphicsAPI GetAPI() const { return currentAPI; }
    bool IsInitialized() const { return initialized; }

    // Platform detection
    static GraphicsAPI GetPlatformDefaultAPI();

private:
    std::unique_ptr<MetalRenderer> metalRenderer;
    std::unique_ptr<Renderer> openGLRenderer;  // Assuming we have access to original Renderer
    
    GraphicsAPI currentAPI;
    bool initialized;
    void* windowHandle;
    int width, height;
};

} // namespace Graphics
} // namespace Engine