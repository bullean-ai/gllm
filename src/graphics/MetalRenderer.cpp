#include "Graphics/MetalRenderer.h"
#include "Graphics/MetalShaderManager.h"
#include "Utils/Logger.h"
#include <iostream>

#ifdef __APPLE__
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#endif

namespace Engine {
namespace Graphics {

MetalRenderer::MetalRenderer() 
    : device(nullptr), commandQueue(nullptr), commandBuffer(nullptr), 
      renderPass(nullptr), renderEncoder(nullptr), pipelineState(nullptr),
      depthStencilState(nullptr), defaultLibrary(nullptr), metalLayer(nullptr),
      width(0), height(0), initialized(false), shaderManager(nullptr) {
    shaderManager = new MetalShaderManager();
}

MetalRenderer::~MetalRenderer() {
    Shutdown();
    if (shaderManager) {
        delete shaderManager;
        shaderManager = nullptr;
    }
}

bool MetalRenderer::Initialize(void* windowHandle, int width, int height) {
#ifdef __APPLE__
    // On macOS, we need to setup Metal
    this->width = width;
    this->height = height;
    
    // Get the Metal device
    id<MTLDevice> metalDevice = MTLCreateSystemDefaultDevice();
    if (!metalDevice) {
        Utils::Logger::Error("Failed to create Metal device!");
        return false;
    }
    
    device = (__bridge_retained void*)metalDevice;
    
    // Create command queue
    id<MTLCommandQueue> queue = [metalDevice newCommandQueue];
    if (!queue) {
        Utils::Logger::Error("Failed to create Metal command queue!");
        return false;
    }
    commandQueue = (__bridge_retained void*)queue;
    
    // Create the default library (for shaders)
    id<MTLLibrary> library = [metalDevice newDefaultLibrary];
    if (!library) {
        Utils::Logger::Error("Failed to create Metal default library!");
        return false;
    }
    defaultLibrary = (__bridge_retained void*)library;
    
    // Setup Metal layer for the window
    if (windowHandle) {
        NSView* nsView = (__bridge NSView*)windowHandle;
        CAMetalLayer* layer = [CAMetalLayer layer];
        layer.device = metalDevice;
        layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
        layer.framebufferOnly = YES;
        layer.contentsScale = nsView.window.backingScaleFactor;
        
        nsView.layer = layer;
        nsView.wantsLayer = YES;
        
        metalLayer = (__bridge_retained void*)layer;
    }
    
    // Configure the Metal layer size
    if (metalLayer) {
        CAMetalLayer* layer = (__bridge CAMetalLayer*)metalLayer;
        layer.frame = CGRectMake(0, 0, width, height);
    }
    
    initialized = true;
    std::cout << "Metal renderer initialized successfully!" << std::endl;
    return true;
    
#else
    // For non-Apple platforms, Metal is not available
    Utils::Logger::Error("Metal is not supported on this platform!");
    return false;
#endif
}

void MetalRenderer::Shutdown() {
#ifdef __APPLE__
    if (pipelineState) {
        // MTLRelease((__bridge id<pipelineState>)pipelineState);
        pipelineState = nullptr;
    }
    
    if (depthStencilState) {
        // MTLRelease((__bridge id<depthStencilState>)depthStencilState);
        depthStencilState = nullptr;
    }
    
    if (renderEncoder) {
        // End encoding if needed
        renderEncoder = nullptr;
    }
    
    if (commandBuffer) {
        // id<MTLCommandBuffer> buffer = (__bridge_transfer id<MTLCommandBuffer>)commandBuffer;
        // [buffer commit];
        commandBuffer = nullptr;
    }
    
    if (commandQueue) {
        // MTLRelease((__bridge id<commandQueue>)commandQueue);
        commandQueue = nullptr;
    }
    
    if (device) {
        // MTLRelease((__bridge id<device>)device);
        device = nullptr;
    }
    
    if (defaultLibrary) {
        // MTLRelease((__bridge id<defaultLibrary>)defaultLibrary);
        defaultLibrary = nullptr;
    }
    
    if (metalLayer) {
        // MTLRelease((__bridge id<metalLayer>)metalLayer);
        metalLayer = nullptr;
    }
#endif
    initialized = false;
}

void MetalRenderer::BeginFrame() {
#ifdef __APPLE__
    if (!initialized) return;
    
    // Create a new command buffer
    id<MTLCommandQueue> queue = (__bridge id<MTLCommandQueue>)commandQueue;
    id<MTLCommandBuffer> buffer = [queue commandBuffer];
    commandBuffer = (__bridge_retained void*)buffer;
    
    // Configure render pass descriptor
    id<CAMetalLayer> layer = (__bridge CAMetalLayer*)metalLayer;
    MTLRenderPassDescriptor* passDescriptor = [MTLRenderPassDescriptor renderPassDescriptor];
    
    passDescriptor.colorAttachments[0].texture = (id<MTLTexture>)[layer nextDrawable].texture;
    passDescriptor.colorAttachments[0].loadAction = MTLLoadActionClear;
    passDescriptor.colorAttachments[0].storeAction = MTLStoreActionStore;
    passDescriptor.colorAttachments[0].clearColor = MTLClearColorMake(0.1, 0.1, 0.1, 1.0);
    
    // Create render encoder
    id<MTLCommandBuffer> cmdBuffer = (__bridge id<MTLCommandBuffer>)commandBuffer;
    id<MTLRenderCommandEncoder> encoder = [cmdBuffer renderCommandEncoderWithDescriptor:passDescriptor];
    renderEncoder = (__bridge_retained void*)encoder;
#endif
}

void MetalRenderer::EndFrame() {
#ifdef __APPLE__
    if (!initialized) return;
    
    // End the render encoding
    if (renderEncoder) {
        id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
        [encoder endEncoding];
        renderEncoder = nullptr;
        
        // Schedule the drawable to be presented
        id<CAMetalLayer> layer = (__bridge CAMetalLayer*)metalLayer;
        id<CAMetalDrawable> drawable = [layer nextDrawable];
        id<MTLCommandBuffer> cmdBuffer = (__bridge id<MTLCommandBuffer>)commandBuffer;
        [cmdBuffer presentDrawable:drawable];
        
        // Commit the command buffer
        [cmdBuffer commit];
        
        // We can't use the command buffer after commit, so release it
        commandBuffer = nullptr;
    }
#endif
}

void MetalRenderer::Clear(float r, float g, float b, float a) {
    // This is handled in the render pass descriptor in BeginFrame
    // The clear color is set there
}

void* MetalRenderer::CreateBuffer(size_t size, const void* data) {
#ifdef __APPLE__
    if (!initialized) return nullptr;
    
    id<MTLDevice> mtlDevice = (__bridge id<MTLDevice>)device;
    MTLResourceOptions options = MTLResourceCPUCacheModeDefaultCache | MTLResourceStorageModeManaged;
    
    id<MTLBuffer> buffer = [mtlDevice 
        newBufferWithBytes:data
        length:size
        options:options
    ];
    
    if (!buffer) {
        Utils::Logger::Error("Failed to create Metal buffer!");
        return nullptr;
    }
    
    return (__bridge_retained void*)buffer;
#else
    return nullptr;
#endif
}

void* MetalRenderer::CreateTexture(int width, int height, void* data) {
#ifdef __APPLE__
    if (!initialized) return nullptr;
    
    id<MTLDevice> mtlDevice = (__bridge id<MTLDevice>)device;
    
    MTLTextureDescriptor* descriptor = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                            width:width
                                                                           height:height
                                                                        mipmapped:NO];
    descriptor.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
    
    id<MTLTexture> texture = [mtlDevice newTextureWithDescriptor:descriptor];
    
    if (!texture) {
        Utils::Logger::Error("Failed to create Metal texture!");
        return nullptr;
    }
    
    return (__bridge_retained void*)texture;
#else
    return nullptr;
#endif
}

void* MetalRenderer::CreateShader(const std::string& vertexFunctionName, const std::string& fragmentFunctionName) {
#ifdef __APPLE__
    if (!initialized) return nullptr;
    
    id<MTLDevice> mtlDevice = (__bridge id<MTLDevice>)device;
    id<MTLLibrary> library = (__bridge id<MTLLibrary>)defaultLibrary;
    
    // Get the vertex and fragment functions
    id<MTLFunction> vertexFunction = [library newFunctionWithName:@(vertexFunctionName.c_str())];
    id<MTLFunction> fragmentFunction = [library newFunctionWithName:@(fragmentFunctionName.c_str())];
    
    if (!vertexFunction || !fragmentFunction) {
        Utils::Logger::Error("Failed to find Metal shader functions: " + vertexFunctionName + ", " + fragmentFunctionName);
        return nullptr;
    }
    
    // Create render pipeline descriptor
    MTLRenderPipelineDescriptor* pipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    pipelineDescriptor.vertexFunction = vertexFunction;
    pipelineDescriptor.fragmentFunction = fragmentFunction;
    pipelineDescriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    pipelineDescriptor.colorAttachments[0].blendingEnabled = YES;
    pipelineDescriptor.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
    pipelineDescriptor.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
    pipelineDescriptor.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineDescriptor.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineDescriptor.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    pipelineDescriptor.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    
    NSError* error = nil;
    id<MTLRenderPipelineState> pipelineState = [mtlDevice newRenderPipelineStateWithDescriptor:pipelineDescriptor
                                                                                        error:&error];
    
    if (!pipelineState) {
        Utils::Logger::Error("Failed to create Metal pipeline state: " + std::string([error.localizedDescription UTF8String]));
        return nullptr;
    }
    
    return (__bridge_retained void*)pipelineState;
#else
    return nullptr;
#endif
}

void* MetalRenderer::CreateShaderFromLibrary(const std::string& libraryPath, const std::string& vertexFunctionName, const std::string& fragmentFunctionName) {
    if (!shaderManager) return nullptr;
    
    void* library = shaderManager->LoadShaderLibrary(libraryPath);
    if (!library) {
        Utils::Logger::Error("Failed to load shader library: " + libraryPath);
        return nullptr;
    }
    
    return shaderManager->CreateRenderPipelineState(
        device,
        library,
        vertexFunctionName,
        fragmentFunctionName,
        (int)MTLPixelFormatBGRA8Unorm
    );
}

void MetalRenderer::DrawIndexed(int indexCount, int instanceCount, int firstIndex, int vertexOffset, int firstInstance) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder) return;
    
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    
    // Set the pipeline state if available
    if (pipelineState) {
        id<MTLRenderPipelineState> pipeline = (__bridge id<MTLRenderPipelineState>)pipelineState;
        [encoder setRenderPipelineState:pipeline];
    }
    
    // Perform the draw call
    [encoder drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                         indexCount:indexCount
                          indexType:MTLIndexTypeUInt16
                        indexBuffer:nil  // We would pass actual index buffer here
                  indexBufferOffset:0
                       instanceCount:instanceCount];
#endif
}

void MetalRenderer::DrawArrays(int vertexCount, int instanceCount, int firstVertex, int firstInstance) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder) return;
    
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    
    // Set the pipeline state if available
    if (pipelineState) {
        id<MTLRenderPipelineState> pipeline = (__bridge id<MTLRenderPipelineState>)pipelineState;
        [encoder setRenderPipelineState:pipeline];
    }
    
    // Perform the draw call
    [encoder drawPrimitives:MTLPrimitiveTypeTriangle
                vertexStart:firstVertex
                vertexCount:vertexCount
             instanceCount:instanceCount
            baseInstance:firstInstance];
#endif
}

void MetalRenderer::SetPipelineState(void* pipelineState) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder) return;
    
    if (pipelineState) {
        id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
        id<MTLRenderPipelineState> mtlPipelineState = (__bridge id<MTLRenderPipelineState>)pipelineState;
        [encoder setRenderPipelineState:mtlPipelineState];
        this->pipelineState = pipelineState;
    }
#endif
}

void MetalRenderer::SetVertexBuffer(void* buffer, int bufferIndex, size_t offset) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder || !buffer) return;
    
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    id<MTLBuffer> mtlBuffer = (__bridge id<MTLBuffer>)buffer;
    
    [encoder setVertexBuffer:mtlBuffer
                     offset:offset
                     atIndex:bufferIndex];
#endif
}

void MetalRenderer::SetFragmentBuffer(void* buffer, int bufferIndex, size_t offset) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder || !buffer) return;
    
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    id<MTLBuffer> mtlBuffer = (__bridge id<MTLBuffer>)buffer;
    
    [encoder setFragmentBuffer:mtlBuffer
                       offset:offset
                       atIndex:bufferIndex];
#endif
}

void MetalRenderer::SetViewport(int x, int y, int width, int height) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder) return;
    
    MTLViewport viewport = {x, y, width, height, 0.0, 1.0};
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    [encoder setViewport:viewport];
#endif
}

void MetalRenderer::SetScissorRect(int x, int y, int width, int height) {
#ifdef __APPLE__
    if (!initialized || !renderEncoder) return;
    
    MTLScissorRect scissor = {x, y, width, height};
    id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)renderEncoder;
    [encoder setScissorRect:scissor];
#endif
}

} // namespace Graphics
} // namespace Engine