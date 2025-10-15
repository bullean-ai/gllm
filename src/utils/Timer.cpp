#include "Utils/Timer.h"
#include <thread>

namespace Engine {
    Timer::Timer() {
        Reset();
    }

    void Timer::Reset() {
        startTime = std::chrono::steady_clock::now();
        lastFrameTime = startTime;
    }

    float Timer::GetElapsedSeconds() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - startTime);
        return static_cast<float>(duration.count()) / 1000000.0f;
    }

    float Timer::GetElapsedMilliseconds() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - startTime);
        return static_cast<float>(duration.count()) / 1000.0f;
    }

    unsigned long long Timer::GetElapsedMicroseconds() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - startTime);
        return duration.count();
    }

    float Timer::Tick() {
        auto now = std::chrono::steady_clock::now();
        auto deltaTime = std::chrono::duration_cast<std::chrono::microseconds>(now - lastFrameTime);
        lastFrameTime = now;
        
        return static_cast<float>(deltaTime.count()) / 1000000.0f;
    }

    void Timer::Sleep(unsigned int milliseconds) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }
}