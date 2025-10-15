#pragma once

#include <memory>
#include "Graphics/Mesh.h"

namespace Engine {
    class Renderer;
    class Timer;
    class Shader;
    
    class Engine {
    public:
        Engine();
        ~Engine();

        bool Initialize();
        void Run();
        void Shutdown();

        void SetTargetFPS(unsigned int fps) { targetFPS = fps; }
        unsigned int GetTargetFPS() const { return targetFPS; }

    private:
        bool isRunning;
        unsigned int targetFPS;
        std::unique_ptr<Renderer> renderer;
        std::unique_ptr<Timer> timer;
        std::unique_ptr<Shader> shader;
        Mesh cube;
        Mesh* cubeMesh;
        
        void Update(float deltaTime);
        void Render();
    };
}