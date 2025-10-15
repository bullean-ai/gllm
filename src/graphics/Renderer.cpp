#include "Graphics/Renderer.h"
#include <iostream>

namespace Engine {
    Renderer::Renderer() : window(nullptr), camera(nullptr) {
        clearColor[0] = 0.1f;
        clearColor[1] = 0.1f;
        clearColor[2] = 0.1f;
        clearColor[3] = 1.0f;
    }

    Renderer::~Renderer() {
        Shutdown();
    }

    bool Renderer::Initialize() {
        std::cout << "Initializing Renderer..." << std::endl;

        window = std::make_unique<Window>("Game Engine Renderer", 1280, 720, 100, 100);
        if (!window->Initialize()) {
            std::cerr << "Failed to initialize window!" << std::endl;
            return false;
        }

        std::cout << "Window initialized successfully!" << std::endl;
        std::cout << "Window dimensions: " << window->GetWidth() << "x" << window->GetHeight() << std::endl;

        // Create and initialize camera
        camera = std::make_unique<Camera>();
        camera->SetPosition(Math::Vector3(0.0f, 0.0f, 3.0f));
        camera->LookAt(Math::Vector3(0.0f, 0.0f, 0.0f));

        // Enable depth testing
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        // Enable blending
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        std::cout << "Renderer initialized successfully!" << std::endl;
        return true;
    }

    void Renderer::BeginFrame() {
        // Clear the screen
        Clear();
    }

    void Renderer::EndFrame() {
        // Swap buffers
        if (window) {
            window->SwapBuffers();
        }
    }

    void Renderer::Clear() {
        glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::Shutdown() {
        camera = nullptr;
        window = nullptr;
    }

    void Renderer::SetClearColor(float r, float g, float b, float a) {
        clearColor[0] = r;
        clearColor[1] = g;
        clearColor[2] = b;
        clearColor[3] = a;
    }

    void Renderer::RenderMesh(const Mesh& mesh, const Shader& shader) {
        shader.Use();
        
        // Pass camera matrices to shader if they exist
        if (camera) {
            shader.SetMat4("view", camera->GetViewMatrix().elements[0]);
            shader.SetMat4("projection", camera->GetProjectionMatrix().elements[0]);
        }
        
        mesh.Render();
    }

    void Renderer::SetWindowTitle(const std::string& title) {
        if (window) {
            window->SetTitle(title);
        }
    }

    void Renderer::SetWindowSize(int width, int height) {
        if (window) {
            window->SetSize(width, height);
        }
    }

    void Renderer::SetWindowPosition(int x, int y) {
        if (window) {
            window->SetPosition(x, y);
        }
    }

    void Renderer::SetFullscreen(bool fullscreen) {
        if (window) {
            window->SetFullscreen(fullscreen);
        }
    }

    void Renderer::CenterWindow() {
        if (window) {
            window->CenterWindow();
        }
    }
}