#include "Graphics/Texture.h"
#include <iostream>

namespace Engine {
    Texture::Texture() : id(0), width(0), height(0), channels(0) {
    }

    Texture::Texture(const std::string& path, bool gamma) : id(0), width(0), height(0), channels(0) {
        LoadFromFile(path, gamma);
    }

    Texture::~Texture() {
        if (id != 0) {
            glDeleteTextures(1, &id);
        }
    }

    bool Texture::LoadFromFile(const std::string& path, bool gamma) {
        // Since we don't have SOIL or stb_image in our project yet,
        // I'll create a placeholder that creates a simple procedural texture
        // In a real implementation, we would load from file
        
        // For now, create a placeholder texture
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);

        // Set texture wrapping/filtering options
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // For demonstration, create a simple 2x2 pixel texture
        unsigned char pixels[] = {
            255, 0, 0,   0, 255, 0,    // Red, Green
            0, 0, 255,   255, 255, 0   // Blue, Yellow
        };
        
        width = 2;
        height = 2;
        channels = 3;

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
        
        std::cout << "Created placeholder texture: " << path << std::endl;
        return true; // Placeholder return
    }

    void Texture::Bind(unsigned int slot) const {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, id);
    }

    void Texture::Unbind() const {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}