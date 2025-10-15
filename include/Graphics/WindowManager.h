#pragma once

#include "Graphics/Window.h"
#include <vector>
#include <memory>

namespace Engine {
namespace Graphics {

    class WindowManager {
    public:
        WindowManager();
        ~WindowManager();

        // Create a new window
        Window* CreateWindow(const std::string& title = "Game Window", 
                            int width = 800, 
                            int height = 600, 
                            int posX = 100, 
                            int posY = 100);

        // Get window by index
        Window* GetWindow(size_t index);
        
        // Get window by title
        Window* GetWindow(const std::string& title);
        
        // Get active window
        Window* GetActiveWindow() const;
        
        // Set active window
        void SetActiveWindow(Window* window);
        
        // Destroy a window
        void DestroyWindow(Window* window);
        
        // Destroy window by index
        void DestroyWindow(size_t index);
        
        // Update all windows
        void Update();
        
        // Poll events for all windows
        void PollEvents();
        
        // Swap buffers for all windows
        void SwapBuffers();
        
        // Close all windows
        void CloseAllWindows();
        
        // Get window count
        size_t GetWindowCount() const { return windows.size(); }
        
        // Check if any window is open
        bool HasOpenWindows() const;

    private:
        std::vector<std::unique_ptr<Window>> windows;
        Window* activeWindow;
    };

} // namespace Graphics
} // namespace Engine