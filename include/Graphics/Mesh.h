#pragma once

#include <vector>
#include <GL/glew.h>

namespace Engine {
    struct Vertex {
        float position[3];
        float normal[3];
        float texCoords[2];
    };

    class Mesh {
    public:
        Mesh();
        Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        ~Mesh();

        void SetupMesh();
        void Render() const;

    private:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        
        GLuint VAO, VBO, EBO;
    };
}