#pragma once

#ifdef __APPLE__
#include <Metal/Metal.h>
#include <QuartzCore/CAMetalLayer.h>
#endif

#include <string>

namespace Engine {
namespace Graphics {

class MetalShaderManager;

class MetalRenderer {
public:
    MetalRenderer();
    ~MetalRenderer();

    bool Initialize(void* windowHandle, int width, int height);
    void Shutdown();

    // Rendering functions
    void BeginFrame();
    void EndFrame();
    void Clear(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f);

    // Resource management
    void* CreateBuffer(size_t size, const void* data);
    void* CreateTexture(int width, int height, void* data);
    void* CreateShader(const std::string& vertexFunctionName, const std::string& fragmentFunctionName);
    void* CreateShaderFromLibrary(const std::string& libraryPath, const std::string& vertexFunctionName, const std::string& fragmentFunctionName);

    // Draw commands
    void DrawIndexed(int indexCount, int instanceCount = 1, int firstIndex = 0, int vertexOffset = 0, int firstInstance = 0);
    void DrawArrays(int vertexCount, int instanceCount = 1, int firstVertex = 0, int firstInstance = 0);

    // Utility functions
    void SetViewport(int x, int y, int width, int height);
    void SetScissorRect(int x, int y, int width, int height);
    void SetPipelineState(void* pipelineState);
    void SetVertexBuffer(void* buffer, int bufferIndex, size_t offset = 0);
    void SetFragmentBuffer(void* buffer, int bufferIndex, size_t offset = 0);

    // Getters
    void* GetDevice() const { return device; }
    void* GetCommandQueue() const { return commandQueue; }
    void* GetRenderEncoder() const { return renderEncoder; }

private:
    void* device;           // id<MTLDevice>
    void* commandQueue;     // id<MTLCommandQueue>
    void* commandBuffer;    // id<MTLCommandBuffer>
    void* renderPass;       // id<MTLRenderPassDescriptor>
    void* renderEncoder;    // id<MTLRenderCommandEncoder>
    void* pipelineState;    // id<MTLRenderPipelineState>
    void* depthStencilState; // id<MTLDepthStencilState>
    void* defaultLibrary;    // id<MTLLibrary>
    
    void* metalLayer;       // CAMetalLayer*
    
    int width, height;
    bool initialized;
    
    // Shader manager for loading and compiling shaders
    MetalShaderManager* shaderManager;
};

} // namespace Graphics
} // namespace Engine