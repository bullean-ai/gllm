#pragma once

#include <chrono>

namespace Engine {
    class Timer {
    public:
        Timer();

        void Reset();
        float GetElapsedSeconds() const;
        float GetElapsedMilliseconds() const;
        unsigned long long GetElapsedMicroseconds() const;
        
        // Update the timer and return the delta time since last frame
        float Tick();
        
        // Sleep for a specific duration in milliseconds
        static void Sleep(unsigned int milliseconds);

    private:
        std::chrono::steady_clock::time_point startTime;
        std::chrono::steady_clock::time_point lastFrameTime;
    };
}