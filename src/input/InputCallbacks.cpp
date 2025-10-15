#include "Input/InputCallbacks.h"

namespace Engine {
    bool InputCallbacks::callbacksInitialized = false;

    void InputCallbacks::InitializeCallbacks(GLFWwindow* window) {
        if (!callbacksInitialized) {
            glfwSetKeyCallback(window, KeyCallback);
            glfwSetMouseButtonCallback(window, MouseButtonCallback);
            glfwSetCursorPosCallback(window, CursorPositionCallback);
            glfwSetScrollCallback(window, ScrollCallback);
            callbacksInitialized = true;
        }
    }

    void InputCallbacks::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
        KeyState state = (action == GLFW_PRESS || action == GLFW_REPEAT) ? KeyState::PRESSED : KeyState::RELEASED;
        InputManager::GetInstance().SetKeyState(key, state);
    }

    void InputCallbacks::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
        // Convert GLFW mouse button to our system
        // GLFW mouse buttons start from 0, but we'll map them appropriately
        KeyState state = (action == GLFW_PRESS) ? KeyState::PRESSED : KeyState::RELEASED;
        InputManager::GetInstance().SetMouseButtonState(button, state);
    }

    void InputCallbacks::CursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
        InputManager::GetInstance().SetMousePosition(xpos, ypos);
    }

    void InputCallbacks::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
        InputManager::GetInstance().SetMouseWheelOffset(xoffset, yoffset);
    }
}