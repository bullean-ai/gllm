#include "Graphics/Window.h"
#include "Input/InputCallbacks.h"
#include "Utils/Logger.h"
#include <iostream>

namespace Engine {
    Window::Window(const std::string& title, int width, int height, int posX, int posY) 
        : window(nullptr) {
        data.title = title;
        data.width = width;
        data.height = height;
        data.posX = posX;
        data.posY = posY;
        data.vsync = true;
        data.fullscreen = false;
        data.borderless = false;
        data.resizable = true;
    }

    Window::~Window() {
        if (window) {
            glfwDestroyWindow(window);
            window = nullptr;
        }
    }

    bool Window::Initialize() {
        if (!glfwInit()) {
            Utils::Logger::Error("Failed to initialize GLFW!");
            return false;
        }

        // Set GLFW hints for OpenGL version
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        // Create window
        window = glfwCreateWindow(data.width, data.height, data.title.c_str(), nullptr, nullptr);
        if (!window) {
            Utils::Logger::Error("Failed to create GLFW window!");
            glfwTerminate();
            return false;
        }

        // Set current context
        glfwMakeContextCurrent(window);

        // Set window position if not fullscreen or borderless
        if (!data.fullscreen && !data.borderless) {
            glfwSetWindowPos(window, data.posX, data.posY);
        }

        // Set framebuffer size callback
        glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);

        // Ensure the window is not in a closed state at start
        glfwSetWindowShouldClose(window, GLFW_FALSE);

        // Initialize input callbacks
        InputCallbacks::InitializeCallbacks(window);

        // Initialize GLEW
        if (glewInit() != GLEW_OK) {
            Utils::Logger::Error("Failed to initialize GLEW!");
            return false;
        }

        Utils::Logger::Info("OpenGL Version: " + std::string((const char*)glGetString(GL_VERSION)));

        // Enable vsync by default
        SetVSync(data.vsync);

        return true;
    }

    void Window::Update() {
        // Check for close button
        if (glfwWindowShouldClose(window)) {
            Close();
        }
    }

    void Window::SwapBuffers() {
        if (window) {
            glfwSwapBuffers(window);
        } else {
            Utils::Logger::Warning("Attempting to swap buffers on a null window");
        }
    }

    void Window::PollEvents() {
        glfwPollEvents();
    }

    void Window::SetVSync(bool enabled) {
        data.vsync = enabled;
        if (window) {
            glfwSwapInterval(enabled ? 1 : 0);
        } else {
            Utils::Logger::Warning("Attempting to set VSync on a null window");
        }
    }

    bool Window::IsClosed() const {
        return window ? glfwWindowShouldClose(window) : true;
    }

    void Window::Close() {
        if (window) {
            glfwSetWindowShouldClose(window, true);
        }
    }

    void Window::FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
        // Update viewport
        glViewport(0, 0, width, height);
        
        // Potentially update any stored window data if needed
        // Note: This is a static function so we can't directly access 'this'
        // For now we just update the viewport
    }

    void Window::SetTitle(const std::string& title) {
        data.title = title;
        if (window) {
            glfwSetWindowTitle(window, title.c_str());
        }
    }

    void Window::SetSize(int width, int height) {
        data.width = width;
        data.height = height;
        if (window) {
            glfwSetWindowSize(window, width, height);
        }
    }

    void Window::SetPosition(int x, int y) {
        data.posX = x;
        data.posY = y;
        if (window) {
            glfwSetWindowPos(window, x, y);
        }
    }

    void Window::SetFullscreen(bool fullscreen) {
        if (window) {
            if (fullscreen) {
                // Get primary monitor
                GLFWmonitor* monitor = glfwGetPrimaryMonitor();
                const GLFWvidmode* vidmode = glfwGetVideoMode(monitor);
                
                // Store current window attributes before going fullscreen
                int xpos, ypos;
                glfwGetWindowPos(window, &xpos, &ypos);
                data.posX = xpos;
                data.posY = ypos;
                
                int width, height;
                glfwGetWindowSize(window, &width, &height);
                data.width = width;
                data.height = height;
                
                // Enter fullscreen mode
                glfwSetWindowMonitor(window, monitor, 0, 0, vidmode->width, vidmode->height, vidmode->refreshRate);
            } else {
                // Exit fullscreen mode
                glfwSetWindowMonitor(window, nullptr, data.posX, data.posY, data.width, data.height, GLFW_DONT_CARE);
            }
        }
        data.fullscreen = fullscreen;
    }

    void Window::SetBorderless(bool borderless) {
        if (window && !data.fullscreen) { // Don't change borderless state in fullscreen
            int width, height;
            glfwGetWindowSize(window, &width, &height);
            
            if (borderless) {
                // Store current window attributes before making borderless
                int xpos, ypos;
                glfwGetWindowPos(window, &xpos, &ypos);
                data.posX = xpos;
                data.posY = ypos;
                
                // Create borderless window (this is a windowed mode window without decorations)
                glfwSetWindowAttrib(window, GLFW_DECORATED, GLFW_FALSE);
                glfwSetWindowPos(window, 0, 0); // Position at top-left
            } else {
                // Restore window with decorations
                glfwSetWindowAttrib(window, GLFW_DECORATED, GLFW_TRUE);
                glfwSetWindowPos(window, data.posX, data.posY); // Restore original position
            }
        }
        data.borderless = borderless;
    }

    void Window::SetResizable(bool resizable) {
        if (window) {
            glfwSetWindowAttrib(window, GLFW_RESIZABLE, resizable ? GLFW_TRUE : GLFW_FALSE);
        }
        data.resizable = resizable;
    }

    void Window::CenterWindow() {
        if (window) {
            // Get the primary monitor
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            if (monitor) {
                const GLFWvidmode* mode = glfwGetVideoMode(monitor);
                if (mode) {
                    int monitorWidth = mode->width;
                    int monitorHeight = mode->height;
                    
                    int windowX = (monitorWidth - data.width) / 2;
                    int windowY = (monitorHeight - data.height) / 2;
                    
                    glfwSetWindowPos(window, windowX, windowY);
                    data.posX = windowX;
                    data.posY = windowY;
                }
            }
        }
    }
}