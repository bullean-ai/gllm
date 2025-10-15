#pragma once

#include <string>
#include <iostream>

namespace Engine {
    namespace Utils {
        enum class LogLevel {
            DEBUG,
            INFO,
            WARNING,
            ERROR
        };

        class Logger {
        public:
            static void Log(LogLevel level, const std::string& message);
            static void Debug(const std::string& message);
            static void Info(const std::string& message);
            static void Warning(const std::string& message);
            static void Error(const std::string& message);
            
            static void SetLogLevel(LogLevel level);
            
        private:
            static LogLevel currentLogLevel;
        };

        // Simple exception class for engine errors
        class EngineException : public std::exception {
        public:
            EngineException(const std::string& message) : msg(message) {}
            const char* what() const noexcept override {
                return msg.c_str();
            }
            
        private:
            std::string msg;
        };
    }
}