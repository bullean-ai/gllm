#include <vector>
#include "Graphics/Mesh.h"
#include "Math/Vector3.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#endif

namespace Engine {
    namespace Primitives {
        inline Mesh CreateCube() {
            std::vector<Vertex> vertices = {
                // Back face
                {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}}, // Bottom-left
                {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}}, // Bottom-right
                {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}}, // Top-right
                {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}}, // Top-left
                // Front face
                {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}}, // Bottom-left
                {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}}, // Bottom-right
                {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}}, // Top-right
                {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}}, // Top-left
                // Left face
                {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // Top-right
                {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}, // Top-left
                {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}, // Bottom-left
                {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}, // Bottom-right
                // Right face
                {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // Top-left
                {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}, // Top-right
                {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}, // Bottom-right
                {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}, // Bottom-left
                // Top face
                {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}, // Top-left
                {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}}, // Top-right
                {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}}, // Bottom-right
                {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}}, // Bottom-left
                // Bottom face
                {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}}, // Top-right
                {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}}, // Top-left
                {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}}, // Bottom-left
                {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}}  // Bottom-right
            };
            
            std::vector<unsigned int> indices = {
                // Back face
                0, 1, 2, 2, 3, 0,
                // Front face
                4, 5, 6, 6, 7, 4,
                // Left face
                8, 9, 10, 10, 11, 8,
                // Right face
                12, 13, 14, 14, 15, 12,
                // Top face
                16, 17, 18, 18, 19, 16,
                // Bottom face
                20, 21, 22, 22, 23, 20
            };
            
            return Mesh(vertices, indices);
        }
        
        inline Mesh CreatePlane(float width = 1.0f, float depth = 1.0f, unsigned int subdivisions = 1) {
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;
            
            float halfWidth = width / 2.0f;
            float halfDepth = depth / 2.0f;
            
            float segmentWidth = width / subdivisions;
            float segmentDepth = depth / subdivisions;
            
            // Create vertices
            for (unsigned int z = 0; z <= subdivisions; ++z) {
                for (unsigned int x = 0; x <= subdivisions; ++x) {
                    float xPos = -halfWidth + x * segmentWidth;
                    float zPos = -halfDepth + z * segmentDepth;
                    
                    Vertex vertex;
                    vertex.position[0] = xPos;
                    vertex.position[1] = 0.0f;
                    vertex.position[2] = zPos;
                    
                    vertex.normal[0] = 0.0f;
                    vertex.normal[1] = 1.0f;
                    vertex.normal[2] = 0.0f;
                    
                    vertex.texCoords[0] = (float)x / subdivisions;
                    vertex.texCoords[1] = (float)z / subdivisions;
                    
                    vertices.push_back(vertex);
                }
            }
            
            // Create indices
            for (unsigned int z = 0; z < subdivisions; ++z) {
                for (unsigned int x = 0; x < subdivisions; ++x) {
                    unsigned int topLeft = (z * (subdivisions + 1)) + x;
                    unsigned int topRight = topLeft + 1;
                    unsigned int bottomLeft = ((z + 1) * (subdivisions + 1)) + x;
                    unsigned int bottomRight = bottomLeft + 1;
                    
                    // First triangle
                    indices.push_back(topLeft);
                    indices.push_back(bottomLeft);
                    indices.push_back(topRight);
                    
                    // Second triangle
                    indices.push_back(topRight);
                    indices.push_back(bottomLeft);
                    indices.push_back(bottomRight);
                }
            }
            
            return Mesh(vertices, indices);
        }
        
        inline Mesh CreateSphere(float radius = 0.5f, unsigned int rings = 16, unsigned int sectors = 16) {
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;
            
            float const R = 1.0f / (float)(rings - 1);
            float const S = 1.0f / (float)(sectors - 1);
            
            for (unsigned int r = 0; r < rings; ++r) {
                for (unsigned int s = 0; s < sectors; ++s) {
                    float y = sin(-M_PI_2 + M_PI * r * R);
                    float x = cos(2 * M_PI * s * S) * sin(M_PI * r * R);
                    float z = sin(2 * M_PI * s * S) * sin(M_PI * r * R);
                    
                    Vertex vertex;
                    vertex.position[0] = x * radius;
                    vertex.position[1] = y * radius;
                    vertex.position[2] = z * radius;
                    
                    vertex.normal[0] = x;
                    vertex.normal[1] = y;
                    vertex.normal[2] = z;
                    
                    vertex.texCoords[0] = s * S;
                    vertex.texCoords[1] = r * R;
                    
                    vertices.push_back(vertex);
                }
            }
            
            for (unsigned int r = 0; r < rings - 1; ++r) {
                for (unsigned int s = 0; s < sectors - 1; ++s) {
                    unsigned int first = r * sectors + s;
                    unsigned int second = first + sectors;
                    
                    indices.push_back(first);
                    indices.push_back(second);
                    indices.push_back(first + 1);
                    
                    indices.push_back(first + 1);
                    indices.push_back(second);
                    indices.push_back(second + 1);
                }
            }
            
            return Mesh(vertices, indices);
        }
        
        inline Mesh CreateQuad() {
            std::vector<Vertex> vertices = {
                // Position           // Normal           // TexCoords
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
                {{0.5f, -0.5f, 0.0f},  {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
                {{0.5f, 0.5f, 0.0f},  {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
                {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}}
            };
            
            std::vector<unsigned int> indices = {
                0, 1, 2,
                2, 3, 0
            };
            
            return Mesh(vertices, indices);
        }
    }
}