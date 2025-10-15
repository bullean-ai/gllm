#pragma once

#include "Graphics/Camera.h"
#include "Graphics/Shader.h"
#include "Graphics/Mesh.h"
#include "Graphics/Window.h"
#include <GL/glew.h>
#include <memory>

namespace Engine {
    class Renderer {
    public:
        Renderer();
        ~Renderer();

        bool Initialize();
        void BeginFrame();
        void EndFrame();
        void Clear();
        void Shutdown();

        void SetClearColor(float r, float g, float b, float a = 1.0f);
        
        Window* GetWindow() { return window.get(); }
        Camera* GetCamera() { return camera.get(); }

        // Basic rendering functions
        void RenderMesh(const Mesh& mesh, const Shader& shader);
        
        // Window management through renderer
        void SetWindowTitle(const std::string& title);
        void SetWindowSize(int width, int height);
        void SetWindowPosition(int x, int y);
        void SetFullscreen(bool fullscreen);
        void CenterWindow();

    private:
        std::unique_ptr<Window> window;
        std::unique_ptr<Camera> camera;
        float clearColor[4];
    };
}