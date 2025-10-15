#include "Graphics/MetalShaderManager.h"
#include "Utils/Logger.h"
#include <fstream>
#include <sstream>

#ifdef __APPLE__
#include <Metal/Metal.h>
#endif

namespace Engine {
namespace Graphics {

MetalShaderManager::MetalShaderManager() {
}

MetalShaderManager::~MetalShaderManager() {
}

std::string MetalShaderManager::ReadShaderFile(const std::string& filepath) {
    std::ifstream file;
    std::stringstream stream;

    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        file.open(filepath);
        stream << file.rdbuf();
        file.close();
        return stream.str();
    } catch (std::ifstream::failure& e) {
        Utils::Logger::Error("Metal shader file reading failed: " + filepath);
        return "";
    }
}

void* MetalShaderManager::LoadShaderLibrary(const std::string& filepath) {
#ifdef __APPLE__
    std::string sourceCode = ReadShaderFile(filepath);
    if (sourceCode.empty()) {
        Utils::Logger::Error("Failed to read Metal shader file: " + filepath);
        return nullptr;
    }

    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    if (!device) {
        Utils::Logger::Error("Failed to create Metal device for shader compilation");
        return nullptr;
    }

    NSError* error = nil;
    id<MTLLibrary> library = [device 
        newLibraryWithSource:@(sourceCode.c_str())
        options:nil
        error:&error
    ];

    if (!library) {
        Utils::Logger::Error("Failed to compile Metal shader library: " + 
                           std::string([error.localizedDescription UTF8String]));
        return nullptr;
    }

    return (__bridge_retained void*)library;
#else
    Utils::Logger::Error("Metal is not supported on this platform");
    return nullptr;
#endif
}

void* MetalShaderManager::GetFunction(void* library, const std::string& functionName) {
#ifdef __APPLE__
    if (!library) return nullptr;

    id<MTLLibrary> mtlLibrary = (__bridge id<MTLLibrary>)library;
    id<MTLFunction> function = [mtlLibrary newFunctionWithName:@(functionName.c_str())];

    if (!function) {
        Utils::Logger::Error("Failed to find Metal function: " + functionName);
        return nullptr;
    }

    return (__bridge_retained void*)function;
#else
    return nullptr;
#endif
}

void* MetalShaderManager::CreateRenderPipelineState(
    void* device,
    void* library,
    const std::string& vertexFunctionName,
    const std::string& fragmentFunctionName,
    int colorPixelFormat) {
#ifdef __APPLE__
    if (!device || !library) {
        Utils::Logger::Error("Invalid device or library for pipeline creation");
        return nullptr;
    }

    id<MTLDevice> mtlDevice = (__bridge id<MTLDevice>)device;
    id<MTLLibrary> mtlLibrary = (__bridge id<MTLLibrary>)library;

    // Get the vertex and fragment functions
    id<MTLFunction> vertexFunction = [mtlLibrary newFunctionWithName:@(vertexFunctionName.c_str())];
    id<MTLFunction> fragmentFunction = [mtlLibrary newFunctionWithName:@(fragmentFunctionName.c_str())];

    if (!vertexFunction || !fragmentFunction) {
        Utils::Logger::Error("Failed to get vertex or fragment function");
        return nullptr;
    }

    // Create render pipeline descriptor
    MTLRenderPipelineDescriptor* pipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    pipelineDescriptor.vertexFunction = vertexFunction;
    pipelineDescriptor.fragmentFunction = fragmentFunction;
    pipelineDescriptor.colorAttachments[0].pixelFormat = (MTLPixelFormat)colorPixelFormat;
    
    // Configure blending
    pipelineDescriptor.colorAttachments[0].blendingEnabled = YES;
    pipelineDescriptor.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
    pipelineDescriptor.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
    pipelineDescriptor.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineDescriptor.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineDescriptor.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    pipelineDescriptor.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;

    // Create the pipeline state
    NSError* error = nil;
    id<MTLRenderPipelineState> pipelineState = [mtlDevice 
        newRenderPipelineStateWithDescriptor:pipelineDescriptor
        error:&error
    ];

    if (!pipelineState) {
        Utils::Logger::Error("Failed to create Metal pipeline state: " + 
                           std::string([error.localizedDescription UTF8String]));
        return nullptr;
    }

    return (__bridge_retained void*)pipelineState;
#else
    return nullptr;
#endif
}

} // namespace Graphics
} // namespace Engine