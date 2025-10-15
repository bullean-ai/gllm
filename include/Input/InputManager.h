#pragma once

#include <unordered_map>

namespace Engine {
    enum class KeyState {
        RELEASED = 0,
        PRESSED = 1
    };

    enum class MouseButton {
        LEFT = 0,
        RIGHT = 1,
        MIDDLE = 2
    };

    class InputManager {
    public:
        static InputManager& GetInstance();

        void Update();
        bool IsKeyPressed(int key) const;
        bool IsKeyDown(int key) const;
        bool IsKeyReleased(int key) const;

        void SetKeyState(int key, KeyState state);

        // Mouse input
        void SetMousePosition(double x, double y);
        void GetMousePosition(double& x, double& y) const;
        bool IsMouseButtonPressed(int button) const;
        bool IsMouseButtonPressed(MouseButton button) const;
        bool IsMouseButtonReleased(int button) const;
        bool IsMouseButtonReleased(MouseButton button) const;
        bool IsMouseButtonUp(int button) const;
        bool IsMouseButtonUp(MouseButton button) const;
        bool WasMouseButtonPressed(int button) const;
        bool WasMouseButtonPressed(MouseButton button) const;

        void SetMouseButtonState(int button, KeyState state);

        // Mouse wheel
        void SetMouseWheelOffset(double xoffset, double yoffset);
        double GetMouseWheelXOffset() const { return mouseWheelXOffset; }
        double GetMouseWheelYOffset() const { return mouseWheelYOffset; }

        // Get mouse delta since last frame
        double GetMouseDeltaX() const { return mouseX - lastMouseX; }
        double GetMouseDeltaY() const { return mouseY - lastMouseY; }

    private:
        InputManager() = default;
        ~InputManager() = default;

        std::unordered_map<int, KeyState> currentKeys;
        std::unordered_map<int, KeyState> previousKeys;
        std::unordered_map<int, KeyState> currentMouseButtons;
        std::unordered_map<int, KeyState> previousMouseButtons;

        double mouseX, mouseY;
        double lastMouseX, lastMouseY;
        double mouseWheelXOffset, mouseWheelYOffset;
    };
}