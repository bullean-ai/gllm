#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>

namespace Engine {
    struct WindowData {
        std::string title;
        int width;
        int height;
        int posX;
        int posY;
        bool vsync;
        bool fullscreen;
        bool borderless;
        bool resizable;
    };

    class Window {
    public:
        Window(const std::string& title = "Game Engine", int width = 800, int height = 600, int posX = 100, int posY = 100);
        ~Window();

        bool Initialize();
        void Update();
        void SwapBuffers();
        void PollEvents();
        void SetVSync(bool enabled);
        bool IsClosed() const;
        void Close();

        // Window management functions
        void SetTitle(const std::string& title);
        void SetSize(int width, int height);
        void SetPosition(int x, int y);
        void SetFullscreen(bool fullscreen);
        void SetBorderless(bool borderless);
        void SetResizable(bool resizable);
        void CenterWindow();

        GLFWwindow* GetGLFWWindow() const { return window; }
        int GetWidth() const { return data.width; }
        int GetHeight() const { return data.height; }
        int GetPosX() const { return data.posX; }
        int GetPosY() const { return data.posY; }
        bool IsFullscreen() const { return data.fullscreen; }
        bool IsBorderless() const { return data.borderless; }
        bool IsResizable() const { return data.resizable; }

        // Window event callbacks
        static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

    private:
        GLFWwindow* window;
        WindowData data;
    };
}