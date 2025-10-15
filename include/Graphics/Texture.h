#pragma once

#include <GL/glew.h>
#include <string>

namespace Engine {
    class Texture {
    public:
        Texture();
        Texture(const std::string& path, bool gamma = false);
        ~Texture();

        bool LoadFromFile(const std::string& path, bool gamma = false);
        void Bind(unsigned int slot = 0) const;
        void Unbind() const;

        GLuint GetID() const { return id; }
        unsigned int GetWidth() const { return width; }
        unsigned int GetHeight() const { return height; }

    private:
        GLuint id;
        unsigned int width, height;
        unsigned int channels;
    };
}