#include "Utils/ResourceManager.h"
#include <iostream>

namespace Engine {
    // Define static members
    std::unordered_map<std::string, std::unique_ptr<Shader>> ResourceManager::Shaders;

    Shader ResourceManager::LoadShader(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath) {
        Shader shader;
        if (shader.LoadFromFiles(vertexPath, fragmentPath)) {
            Shaders[name] = std::make_unique<Shader>(std::move(shader));
            std::cout << "Shader loaded: " << name << std::endl;
            return shader; // This returns a copy, which is valid since Shader has an ID that's copied
        } else {
            std::cerr << "Failed to load shader: " << name << std::endl;
            return Shader(); // Return empty shader
        }
    }

    Shader ResourceManager::GetShader(const std::string& name) {
        auto it = Shaders.find(name);
        if (it != Shaders.end()) {
            return *(it->second); // Return a copy of the stored shader
        } else {
            std::cerr << "Shader not found: " << name << std::endl;
            return Shader(); // Return empty shader
        }
    }

    void ResourceManager::Clear() {
        Shaders.clear();
    }
}