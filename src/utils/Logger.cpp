#include "Utils/Logger.h"

namespace Engine {
    namespace Utils {
        LogLevel Logger::currentLogLevel = LogLevel::INFO;

        void Logger::Log(LogLevel level, const std::string& message) {
            if (level < currentLogLevel) {
                return; // Don't log messages below current log level
            }

            std::string prefix;
            switch (level) {
                case LogLevel::DEBUG:
                    prefix = "[DEBUG] ";
                    break;
                case LogLevel::INFO:
                    prefix = "[INFO] ";
                    break;
                case LogLevel::WARNING:
                    prefix = "[WARN] ";
                    break;
                case LogLevel::ERROR:
                    prefix = "[ERROR] ";
                    break;
            }

            std::cout << prefix << message << std::endl;
        }

        void Logger::Debug(const std::string& message) {
            Log(LogLevel::DEBUG, message);
        }

        void Logger::Info(const std::string& message) {
            Log(LogLevel::INFO, message);
        }

        void Logger::Warning(const std::string& message) {
            Log(LogLevel::WARNING, message);
        }

        void Logger::Error(const std::string& message) {
            Log(LogLevel::ERROR, message);
        }

        void Logger::SetLogLevel(LogLevel level) {
            currentLogLevel = level;
        }
    }
}