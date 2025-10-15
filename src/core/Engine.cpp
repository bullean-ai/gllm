#include "Core/Engine.h"
#include "Graphics/Renderer.h"
#include "Graphics/Window.h"
#include "Graphics/Camera.h"
#include "Graphics/Primitives.h"
#include "Graphics/Shader.h"
#include "Input/InputManager.h"
#include "Utils/Timer.h"
#include "Math/Matrix4.h"
#include <iostream>

namespace Engine {
    Engine::Engine() : isRunning(false), targetFPS(60), renderer(nullptr), timer(nullptr), shader(nullptr), cubeMesh(nullptr) {
    }

    Engine::~Engine() {
    }

    bool Engine::Initialize() {
        std::cout << "Initializing Game Engine..." << std::endl;

        // Initialize timer
        timer = std::make_unique<Timer>();
        
        // Initialize renderer
        renderer = std::make_unique<Renderer>();
        if (!renderer->Initialize()) {
            std::cerr << "Failed to initialize renderer!" << std::endl;
            return false;
        }
        std::cout << "Renderer initialized." << std::endl;

        // Initialize simple cube
        cube = Primitives::CreateCube();
        cubeMesh = &cube;
        
        // Initialize shader
        shader = std::make_unique<Shader>();
        if (!shader->LoadFromFiles("shaders/basic.vert", "shaders/basic.frag")) {
            std::cerr << "Failed to load shader!" << std::endl;
            return false;
        }

        std::cout << "Input manager initialized." << std::endl;

        isRunning = true;
        std::cout << "Game Engine initialized successfully!" << std::endl;

        return true;
    }

    void Engine::Run() {
        std::cout << "Starting game loop..." << std::endl;

        float targetFrameTime = 1.0f / static_cast<float>(targetFPS);
        
        while (isRunning) {
            float deltaTime = timer->Tick();
            
            // Cap frame rate if necessary
            if (targetFPS > 0) {
                float currentFrameTime = deltaTime;
                if (currentFrameTime < targetFrameTime) {
                    // Sleep for the remaining time to cap the frame rate
                    float sleepTime = targetFrameTime - currentFrameTime;
                    Timer::Sleep(static_cast<unsigned int>(sleepTime * 1000.0f));
                }
            }
            
            Update(deltaTime);
            Render();
        }

        Shutdown();
    }

    void Engine::Update(float deltaTime) {
        // Update input manager
        InputManager::GetInstance().Update();

        // Check for exit condition (e.g., ESC key)
        if (InputManager::GetInstance().IsKeyPressed(GLFW_KEY_ESCAPE)) {
            isRunning = false;
        }

        // Handle camera movement with input
        if (renderer) {
            Camera* camera = renderer->GetCamera();
            if (camera) {
                Math::Vector3 pos = camera->GetPosition();
                
                // Move camera based on input
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_W)) {
                    pos.z -= 5.0f * deltaTime; // Move forward
                }
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_S)) {
                    pos.z += 5.0f * deltaTime; // Move backward
                }
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_A)) {
                    pos.x -= 5.0f * deltaTime; // Move left
                }
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_D)) {
                    pos.x += 5.0f * deltaTime; // Move right
                }
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_SPACE)) {
                    pos.y += 5.0f * deltaTime; // Move up
                }
                if (InputManager::GetInstance().IsKeyDown(GLFW_KEY_LEFT_SHIFT)) {
                    pos.y -= 5.0f * deltaTime; // Move down
                }
                
                camera->SetPosition(pos);
            }
        }

        // Poll window events
        if (renderer) {
            Window* window = renderer->GetWindow();
            if (window) {
                window->PollEvents();
                
                // Check if window is closed
                if (window->IsClosed()) {
                    isRunning = false;
                }
            }
        }

        // TODO: Update ECS systems
        // TODO: Update game objects with deltaTime
    }

    void Engine::Render() {
        if (renderer && cubeMesh && shader) {
            renderer->BeginFrame();
            
            // Set up transformation matrix for the cube
            Math::Matrix4 model = Math::Matrix4::Identity();
            // Rotate the cube over time for visual effect
            static float rotation = 0.0f;
            rotation += 0.5f; // degrees per frame
            model = model * Math::Matrix4::Rotate(rotation, Math::Vector3(0.5f, 1.0f, 0.0f));
            
            // Use the shader and set matrices
            shader->Use();
            
            // Set matrices
            if (renderer->GetCamera()) {
                shader->SetMat4("view", renderer->GetCamera()->GetViewMatrix().elements[0]);
                shader->SetMat4("projection", renderer->GetCamera()->GetProjectionMatrix().elements[0]);
            }
            shader->SetMat4("model", model.elements[0]);
            
            // Set other uniforms
            float objectColor[] = {1.0f, 0.5f, 0.31f};
            float lightColor[] = {1.0f, 1.0f, 1.0f};
            float lightPos[] = {1.0f, 1.0f, 1.0f};
            shader->SetVec3("objectColor", objectColor);
            shader->SetVec3("lightColor", lightColor);
            shader->SetVec3("lightPos", lightPos);
            if (renderer->GetCamera()) {
                Math::Vector3 pos = renderer->GetCamera()->GetPosition();
                float viewPos[] = {pos.x, pos.y, pos.z};
                shader->SetVec3("viewPos", viewPos);
            }
            
            // Render the cube
            cubeMesh->Render();
            
            renderer->EndFrame();
        }
    }

    void Engine::Shutdown() {
        std::cout << "Shutting down Game Engine..." << std::endl;
        renderer.reset();
        shader.reset();
        timer.reset();
        isRunning = false;
    }
}