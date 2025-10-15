#pragma once

#include <string>
#include <unordered_map>
#include <GL/glew.h>

namespace Engine {
    class Shader {
    public:
        Shader();
        ~Shader();

        bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
        void Use() const;
        
        // Uniform setters
        void SetInt(const std::string& name, int value) const;
        void SetFloat(const std::string& name, float value) const;
        void SetFloat2(const std::string& name, float x, float y) const;
        void SetFloat3(const std::string& name, float x, float y, float z) const;
        void SetFloat4(const std::string& name, float x, float y, float z, float w) const;
        void SetVec2(const std::string& name, const float* vec2) const;
        void SetVec3(const std::string& name, const float* vec3) const;
        void SetVec4(const std::string& name, const float* vec4) const;
        void SetMat4(const std::string& name, const float* mat4) const;
        void SetBool(const std::string& name, bool value) const;

        GLuint GetID() const { return id; }

    private:
        GLuint id;
        mutable std::unordered_map<std::string, GLint> uniformLocations;

        GLuint CompileShader(const std::string& source, GLenum shaderType);
        GLint GetUniformLocation(const std::string& name) const;
        
        static std::string ReadFile(const std::string& filepath);
    };
}