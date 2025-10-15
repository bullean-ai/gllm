#include "Input/InputManager.h"
#include <GLFW/glfw3.h>

namespace Engine {
    InputManager& InputManager::GetInstance() {
        static InputManager instance;
        return instance;
    }

    void InputManager::Update() {
        // Copy current states to previous states
        previousKeys = currentKeys;
        previousMouseButtons = currentMouseButtons;
        
        // Store last mouse position for delta calculation
        lastMouseX = mouseX;
        lastMouseY = mouseY;
        
        // Reset wheel offset after processing
        mouseWheelXOffset = 0.0;
        mouseWheelYOffset = 0.0;
    }

    bool InputManager::IsKeyPressed(int key) const {
        auto currentIt = currentKeys.find(key);
        auto previousIt = previousKeys.find(key);
        
        bool current = (currentIt != currentKeys.end() && currentIt->second == KeyState::PRESSED);
        bool previous = (previousIt != previousKeys.end() && previousIt->second == KeyState::PRESSED);
        
        return current && !previous; // Currently pressed but was not pressed before
    }

    bool InputManager::IsKeyDown(int key) const {
        auto it = currentKeys.find(key);
        return (it != currentKeys.end() && it->second == KeyState::PRESSED);
    }

    bool InputManager::IsKeyReleased(int key) const {
        auto currentIt = currentKeys.find(key);
        auto previousIt = previousKeys.find(key);
        
        bool current = (currentIt != currentKeys.end() && currentIt->second == KeyState::PRESSED);
        bool previous = (previousIt != previousKeys.end() && previousIt->second == KeyState::PRESSED);
        
        return !current && previous; // Currently released but was pressed before
    }

    void InputManager::SetKeyState(int key, KeyState state) {
        currentKeys[key] = state;
    }

    void InputManager::SetMousePosition(double x, double y) {
        mouseX = x;
        mouseY = y;
    }

    void InputManager::GetMousePosition(double& x, double& y) const {
        x = mouseX;
        y = mouseY;
    }

    bool InputManager::IsMouseButtonPressed(int button) const {
        auto currentIt = currentMouseButtons.find(button);
        auto previousIt = previousMouseButtons.find(button);
        
        bool current = (currentIt != currentMouseButtons.end() && currentIt->second == KeyState::PRESSED);
        bool previous = (previousIt != previousMouseButtons.end() && previousIt->second == KeyState::PRESSED);
        
        return current && !previous; // Currently pressed but was not pressed before
    }

    bool InputManager::IsMouseButtonPressed(MouseButton button) const {
        return IsMouseButtonPressed(static_cast<int>(button));
    }

    bool InputManager::IsMouseButtonReleased(int button) const {
        auto currentIt = currentMouseButtons.find(button);
        auto previousIt = previousMouseButtons.find(button);
        
        bool current = (currentIt != currentMouseButtons.end() && currentIt->second == KeyState::PRESSED);
        bool previous = (previousIt != previousMouseButtons.end() && previousIt->second == KeyState::PRESSED);
        
        return !current && previous; // Currently released but was pressed before
    }

    bool InputManager::IsMouseButtonReleased(MouseButton button) const {
        return IsMouseButtonReleased(static_cast<int>(button));
    }

    bool InputManager::IsMouseButtonUp(int button) const {
        auto it = currentMouseButtons.find(button);
        return (it == currentMouseButtons.end() || it->second == KeyState::RELEASED);
    }

    bool InputManager::IsMouseButtonUp(MouseButton button) const {
        return IsMouseButtonUp(static_cast<int>(button));
    }

    bool InputManager::WasMouseButtonPressed(int button) const {
        auto previousIt = previousMouseButtons.find(button);
        return (previousIt != previousMouseButtons.end() && previousIt->second == KeyState::PRESSED);
    }

    bool InputManager::WasMouseButtonPressed(MouseButton button) const {
        return WasMouseButtonPressed(static_cast<int>(button));
    }

    void InputManager::SetMouseButtonState(int button, KeyState state) {
        currentMouseButtons[button] = state;
    }

    void InputManager::SetMouseWheelOffset(double xoffset, double yoffset) {
        mouseWheelXOffset = xoffset;
        mouseWheelYOffset = yoffset;
    }
}