#include "Graphics/WindowManager.h"
#include "Utils/Logger.h"
#include <iostream>

namespace Engine {
namespace Graphics {

    WindowManager::WindowManager() : activeWindow(nullptr) {
    }

    WindowManager::~WindowManager() {
        CloseAllWindows();
    }

    Window* WindowManager::CreateWindow(const std::string& title, int width, int height, int posX, int posY) {
        auto window = std::make_unique<Window>(title, width, height, posX, posY);
        
        if (!window->Initialize()) {
            Utils::Logger::Error("Failed to initialize window: " + title);
            return nullptr;
        }

        Window* windowPtr = window.get();
        windows.push_back(std::move(window));
        
        // Set the first created window as active
        if (!activeWindow) {
            activeWindow = windowPtr;
        }

        std::cout << "Window created: " << title << " (" << width << "x" << height << ")" << std::endl;
        return windowPtr;
    }

    Window* WindowManager::GetWindow(size_t index) {
        if (index < windows.size()) {
            return windows[index].get();
        }
        return nullptr;
    }

    Window* WindowManager::GetWindow(const std::string& title) {
        for (auto& window : windows) {
            // This is a simple comparison - in a real implementation you might want more sophisticated matching
            if (window->GetGLFWWindow() && 
                glfwGetWindowTitle(window->GetGLFWWindow()) == title) {
                return window.get();
            }
        }
        return nullptr;
    }

    Window* WindowManager::GetActiveWindow() const {
        return activeWindow;
    }

    void WindowManager::SetActiveWindow(Window* window) {
        // Verify that the window is managed by this manager
        for (auto& managedWindow : windows) {
            if (managedWindow.get() == window) {
                activeWindow = window;
                return;
            }
        }
    }

    void WindowManager::DestroyWindow(Window* window) {
        auto it = std::find_if(windows.begin(), windows.end(),
            [window](const std::unique_ptr<Window>& w) {
                return w.get() == window;
            });

        if (it != windows.end()) {
            if (activeWindow == window) {
                activeWindow = (windows.size() > 1) ? windows[0].get() : nullptr;
            }
            windows.erase(it);
        }
    }

    void WindowManager::DestroyWindow(size_t index) {
        if (index < windows.size()) {
            if (activeWindow == windows[index].get()) {
                activeWindow = (windows.size() > 1) ? windows[0].get() : nullptr;
            }
            windows.erase(windows.begin() + index);
        }
    }

    void WindowManager::Update() {
        // Update all windows
        for (auto& window : windows) {
            window->Update();
        }
        
        // Remove closed windows
        auto it = std::remove_if(windows.begin(), windows.end(),
            [](const std::unique_ptr<Window>& window) {
                return window->IsClosed();
            });
        
        if (it != windows.end()) {
            windows.erase(it);
            
            // Update active window if needed
            if (activeWindow && activeWindow->IsClosed()) {
                activeWindow = (windows.size() > 0) ? windows[0].get() : nullptr;
            }
        }
    }

    void WindowManager::PollEvents() {
        glfwPollEvents();
    }

    void WindowManager::SwapBuffers() {
        for (auto& window : windows) {
            if (!window->IsClosed()) {
                window->SwapBuffers();
            }
        }
    }

    void WindowManager::CloseAllWindows() {
        for (auto& window : windows) {
            window->Close();
        }
        
        // Actually destroy the windows
        windows.clear();
        activeWindow = nullptr;
    }

    bool WindowManager::HasOpenWindows() const {
        return !windows.empty();
    }

} // namespace Graphics
} // namespace Engine