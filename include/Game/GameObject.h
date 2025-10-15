#pragma once

#include "ECS/Components.h"
#include "Graphics/Mesh.h"
#include "Graphics/Texture.h"
#include "Graphics/Shader.h"
#include "Math/Vector3.h"
#include "Math/Quaternion.h"
#include <string>
#include <memory>

namespace Engine {
    class GameObject {
    public:
        GameObject(const std::string& name = "");
        ~GameObject();

        // Set position, rotation, scale
        void SetPosition(const Math::Vector3& position);
        void SetRotation(const Math::Vector3& rotation); // In degrees
        void SetScale(const Math::Vector3& scale);
        void SetTransform(const Math::Vector3& position, const Math::Vector3& rotation, const Math::Vector3& scale);

        // Get position, rotation, scale
        Math::Vector3 GetPosition() const;
        Math::Vector3 GetRotation() const;
        Math::Vector3 GetScale() const;

        // Attach resources
        void SetMesh(const std::string& meshName);
        void SetTexture(const std::string& textureName);
        void SetShader(const std::string& shaderName);
        
        // Set resources directly
        void SetMeshData(std::shared_ptr<Mesh> mesh);
        void SetTextureData(std::shared_ptr<Texture> texture);
        void SetShaderData(std::shared_ptr<Shader> shader);

        // Get resources
        std::shared_ptr<Mesh> GetMesh() const;
        std::shared_ptr<Texture> GetTexture() const;
        std::shared_ptr<Shader> GetShader() const;

        // Update and render
        void Update(float deltaTime);
        void Render();

        // Transform matrix operations
        Math::Matrix4 GetModelMatrix() const;

        // Get name
        const std::string& GetName() const { return name; }

    private:
        std::string name;
        Math::Vector3 position;
        Math::Vector3 rotation; // In degrees
        Math::Vector3 scale;
        
        std::shared_ptr<Mesh> mesh;
        std::shared_ptr<Texture> texture;
        std::shared_ptr<Shader> shader;
    };
}