#include "Graphics/Shader.h"
#include "Utils/Logger.h"
#include <fstream>
#include <sstream>

namespace Engine {
    Shader::Shader() : id(0) {
    }

    Shader::~Shader() {
        if (id != 0) {
            glDeleteProgram(id);
        }
    }

    bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
        std::string vertexCode = ReadFile(vertexPath);
        std::string fragmentCode = ReadFile(fragmentPath);

        if (vertexCode.empty() || fragmentCode.empty()) {
            Utils::Logger::Error("Failed to read shader files!");
            return false;
        }

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        // Compile shaders
        GLuint vertex = CompileShader(vertexCode, GL_VERTEX_SHADER);
        GLuint fragment = CompileShader(fragmentCode, GL_FRAGMENT_SHADER);

        if (vertex == 0 || fragment == 0) {
            Utils::Logger::Error("Shader compilation failed during LoadFromFiles");
            return false;
        }

        // Create shader program
        id = glCreateProgram();
        glAttachShader(id, vertex);
        glAttachShader(id, fragment);
        glLinkProgram(id);

        // Check for linking errors
        GLint success;
        char infoLog[512];
        glGetProgramiv(id, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(id, 512, NULL, infoLog);
            Utils::Logger::Error("Shader program linking failed: " + std::string(infoLog));
            glDeleteProgram(id);
            id = 0;
            return false;
        }

        // Clean up shaders
        glDetachShader(id, vertex);
        glDetachShader(id, fragment);
        glDeleteShader(vertex);
        glDeleteShader(fragment);

        return true;
    }

    void Shader::Use() const {
        if (id != 0) {
            glUseProgram(id);
        } else {
            Utils::Logger::Warning("Attempting to use a null shader program");
        }
    }

    void Shader::SetInt(const std::string& name, int value) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform1i(location, value);
        }
    }

    void Shader::SetFloat(const std::string& name, float value) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform1f(location, value);
        }
    }

    void Shader::SetFloat2(const std::string& name, float x, float y) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform2f(location, x, y);
        }
    }

    void Shader::SetFloat3(const std::string& name, float x, float y, float z) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform3f(location, x, y, z);
        }
    }

    void Shader::SetFloat4(const std::string& name, float x, float y, float z, float w) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform4f(location, x, y, z, w);
        }
    }

    void Shader::SetVec2(const std::string& name, const float* vec2) const {
        GLint location = GetUniformLocation(name);
        if (location != -1 && vec2 != nullptr) {
            glUniform2fv(location, 1, vec2);
        }
    }

    void Shader::SetVec3(const std::string& name, const float* vec3) const {
        GLint location = GetUniformLocation(name);
        if (location != -1 && vec3 != nullptr) {
            glUniform3fv(location, 1, vec3);
        }
    }

    void Shader::SetVec4(const std::string& name, const float* vec4) const {
        GLint location = GetUniformLocation(name);
        if (location != -1 && vec4 != nullptr) {
            glUniform4fv(location, 1, vec4);
        }
    }

    void Shader::SetMat4(const std::string& name, const float* mat4) const {
        GLint location = GetUniformLocation(name);
        if (location != -1 && mat4 != nullptr) {
            glUniformMatrix4fv(location, 1, GL_FALSE, mat4);
        }
    }

    void Shader::SetBool(const std::string& name, bool value) const {
        GLint location = GetUniformLocation(name);
        if (location != -1) {
            glUniform1i(location, (int)value);
        }
    }

    GLuint Shader::CompileShader(const std::string& source, GLenum shaderType) {
        GLuint shader = glCreateShader(shaderType);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        // Check compilation errors
        GLint success;
        char infoLog[512];
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            std::string type = (shaderType == GL_VERTEX_SHADER) ? "vertex" : "fragment";
            Utils::Logger::Error("Shader compilation failed for " + type + " shader: " + std::string(infoLog));
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    GLint Shader::GetUniformLocation(const std::string& name) const {
        auto it = uniformLocations.find(name);
        if (it != uniformLocations.end()) {
            return it->second;
        }

        if (id == 0) {
            Utils::Logger::Warning("Attempting to get uniform location on a null shader program: " + name);
            return -1;
        }

        GLint location = glGetUniformLocation(id, name.c_str());
        if (location == -1) {
            Utils::Logger::Warning("Uniform " + name + " not found!");
        } else {
            uniformLocations[name] = location;
        }
        return location;
    }

    std::string Shader::ReadFile(const std::string& filepath) {
        std::ifstream file;
        std::stringstream stream;

        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try {
            file.open(filepath);
            stream << file.rdbuf();
            file.close();
            return stream.str();
        } catch (std::ifstream::failure& e) {
            Utils::Logger::Error("Shader file reading failed: " + filepath);
            return "";
        }
    }
}