#pragma once

#include "Graphics/Shader.h"
#include "Graphics/Mesh.h"
#include <unordered_map>
#include <string>
#include <memory>

namespace Engine {
    class ResourceManager {
    public:
        // Load and return a shader
        static Shader LoadShader(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);
        static Shader GetShader(const std::string& name);
        
        // Templates for other resource types would go here
        
        // Clear all resources
        static void Clear();
        
    private:
        static std::unordered_map<std::string, std::unique_ptr<Shader>> Shaders;
        
        // Private constructor to prevent instantiation
        ResourceManager() {}
    };
}