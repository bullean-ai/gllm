#pragma once

#include <string>

namespace Engine {
namespace Graphics {

class MetalShaderManager {
public:
    MetalShaderManager();
    ~MetalShaderManager();

    // Load and compile a Metal shader library from file
    void* LoadShaderLibrary(const std::string& filepath);
    
    // Create a render pipeline state from vertex and fragment function names
    void* CreateRenderPipelineState(
        void* device,           // MTLDevice
        void* library,          // MTLLibrary
        const std::string& vertexFunctionName,
        const std::string& fragmentFunctionName,
        int colorPixelFormat    // MTLPixelFormat
    );
    
    // Get a function from the library
    void* GetFunction(void* library, const std::string& functionName);

private:
    // Helper method to read shader file content
    std::string ReadShaderFile(const std::string& filepath);
};

} // namespace Graphics
} // namespace Engine