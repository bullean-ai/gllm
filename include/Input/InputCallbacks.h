#pragma once

#include "Input/InputManager.h"
#include <GLFW/glfw3.h>

namespace Engine {
    class InputCallbacks {
    public:
        static void InitializeCallbacks(GLFWwindow* window);
        
        // Callback functions
        static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
        static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
        
    private:
        static bool callbacksInitialized;
    };
}