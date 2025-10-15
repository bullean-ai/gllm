#include "Graphics/GraphicsManager.h"
#include "Graphics/MetalRenderer.h"
#include "Graphics/Renderer.h"  // Existing OpenGL renderer
#include "Utils/Logger.h"
#include <iostream>

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

namespace Engine {
namespace Graphics {

GraphicsManager::GraphicsManager() 
    : metalRenderer(nullptr), openGLRenderer(nullptr), 
      currentAPI(GraphicsAPI::Auto), initialized(false), 
      windowHandle(nullptr), width(800), height(600) {
}

GraphicsManager::~GraphicsManager() {
    Shutdown();
}

GraphicsAPI GraphicsManager::GetPlatformDefaultAPI() {
#ifdef __APPLE__
    // On Apple platforms, prefer Metal
    #if TARGET_OS_SIMULATOR
        return GraphicsAPI::OpenGL;  // Simulator doesn't support Metal
    #else
        return GraphicsAPI::Metal;   // Metal on real Apple devices
    #endif
#else
    // On non-Apple platforms, use OpenGL
    return GraphicsAPI::OpenGL;
#endif
}

bool GraphicsManager::Initialize(GraphicsAPI api, void* windowHandle, int width, int height) {
    this->windowHandle = windowHandle;
    this->width = width;
    this->height = height;

    // Determine which API to use
    GraphicsAPI targetAPI = api;
    if (targetAPI == GraphicsAPI::Auto) {
        targetAPI = GetPlatformDefaultAPI();
    }

    // Initialize the appropriate renderer
    switch (targetAPI) {
        case GraphicsAPI::Metal:
#ifdef __APPLE__
            metalRenderer = std::make_unique<MetalRenderer>();
            if (metalRenderer->Initialize(windowHandle, width, height)) {
                currentAPI = GraphicsAPI::Metal;
                initialized = true;
                std::cout << "Initialized Metal renderer" << std::endl;
            } else {
                Utils::Logger::Error("Failed to initialize Metal renderer, falling back to OpenGL");
                // Fall back to OpenGL
                metalRenderer = nullptr;
                [[fallthrough]]; // C++17 fallthrough attribute
            }
#else
            Utils::Logger::Error("Metal is not supported on this platform, using OpenGL");
            [[fallthrough]];
#endif
        case GraphicsAPI::OpenGL:
        default:
            openGLRenderer = std::make_unique<Renderer>();
            if (openGLRenderer->Initialize()) {
                currentAPI = GraphicsAPI::OpenGL;
                initialized = true;
                std::cout << "Initialized OpenGL renderer" << std::endl;
            } else {
                Utils::Logger::Error("Failed to initialize OpenGL renderer");
                return false;
            }
            break;
    }

    return initialized;
}

void GraphicsManager::Shutdown() {
    if (metalRenderer) {
        metalRenderer->Shutdown();
        metalRenderer.reset();
    }
    
    if (openGLRenderer) {
        // Assuming Renderer has a proper shutdown method
        openGLRenderer.reset();
    }
    
    initialized = false;
    currentAPI = GraphicsAPI::Auto;
}

void GraphicsManager::BeginFrame() {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->BeginFrame();
            }
            break;
        case GraphicsAPI::OpenGL:
            if (openGLRenderer) {
                openGLRenderer->BeginFrame();
            }
            break;
        default:
            break;
    }
}

void GraphicsManager::EndFrame() {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->EndFrame();
            }
            break;
        case GraphicsAPI::OpenGL:
            if (openGLRenderer) {
                openGLRenderer->EndFrame();
            }
            break;
        default:
            break;
    }
}

void GraphicsManager::Clear(float r, float g, float b, float a) {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->Clear(r, g, b, a);
            }
            break;
        case GraphicsAPI::OpenGL:
            // OpenGL renderer will handle this in BeginFrame method
            // We might need to add a Clear method to the original Renderer class
            break;
        default:
            break;
    }
}

void* GraphicsManager::CreateBuffer(size_t size, const void* data) {
    if (!initialized) return nullptr;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                return metalRenderer->CreateBuffer(size, data);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
    return nullptr;
}

void* GraphicsManager::CreateTexture(int width, int height, void* data) {
    if (!initialized) return nullptr;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                return metalRenderer->CreateTexture(width, height, data);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
    return nullptr;
}

void* GraphicsManager::CreateShader(const std::string& vertexShader, const std::string& fragmentShader) {
    if (!initialized) return nullptr;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                return metalRenderer->CreateShader(vertexShader, fragmentShader);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
    return nullptr;
}

void GraphicsManager::DrawIndexed(int indexCount, int instanceCount, int firstIndex, int vertexOffset, int firstInstance) {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->DrawIndexed(indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
}

void GraphicsManager::SetViewport(int x, int y, int width, int height) {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->SetViewport(x, y, width, height);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
}

void GraphicsManager::SetScissorRect(int x, int y, int width, int height) {
    if (!initialized) return;

    switch (currentAPI) {
        case GraphicsAPI::Metal:
            if (metalRenderer) {
                metalRenderer->SetScissorRect(x, y, width, height);
            }
            break;
        case GraphicsAPI::OpenGL:
            // Need to implement this in OpenGL renderer
            break;
        default:
            break;
    }
}

} // namespace Graphics
} // namespace Engine