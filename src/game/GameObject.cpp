#include "Game/GameObject.h"
#include "Math/Matrix4.h"
#include <iostream>

namespace Engine {
    GameObject::GameObject(const std::string& name) 
        : name(name), position(0.0f, 0.0f, 0.0f), 
          rotation(0.0f, 0.0f, 0.0f), 
          scale(1.0f, 1.0f, 1.0f),
          mesh(nullptr), texture(nullptr), shader(nullptr) {
    }

    GameObject::~GameObject() {
    }

    void GameObject::SetPosition(const Math::Vector3& position) {
        this->position = position;
    }

    void GameObject::SetRotation(const Math::Vector3& rotation) {
        this->rotation = rotation;
    }

    void GameObject::SetScale(const Math::Vector3& scale) {
        this->scale = scale;
    }

    void GameObject::SetTransform(const Math::Vector3& position, const Math::Vector3& rotation, const Math::Vector3& scale) {
        this->position = position;
        this->rotation = rotation;
        this->scale = scale;
    }

    Math::Vector3 GameObject::GetPosition() const {
        return position;
    }

    Math::Vector3 GameObject::GetRotation() const {
        return rotation;
    }

    Math::Vector3 GameObject::GetScale() const {
        return scale;
    }

    void GameObject::SetMesh(const std::string& meshName) {
        // In a real implementation, this would get the mesh from a resource manager
        std::cout << "Setting mesh for " << name << ": " << meshName << " (simulated)" << std::endl;
    }

    void GameObject::SetTexture(const std::string& textureName) {
        // In a real implementation, this would get the texture from a resource manager
        std::cout << "Setting texture for " << name << ": " << textureName << " (simulated)" << std::endl;
    }

    void GameObject::SetShader(const std::string& shaderName) {
        // In a real implementation, this would get the shader from a resource manager
        std::cout << "Setting shader for " << name << ": " << shaderName << " (simulated)" << std::endl;
    }

    void GameObject::SetMeshData(std::shared_ptr<Mesh> mesh) {
        this->mesh = mesh;
    }

    void GameObject::SetTextureData(std::shared_ptr<Texture> texture) {
        this->texture = texture;
    }

    void GameObject::SetShaderData(std::shared_ptr<Shader> shader) {
        this->shader = shader;
    }

    std::shared_ptr<Mesh> GameObject::GetMesh() const {
        return mesh;
    }

    std::shared_ptr<Texture> GameObject::GetTexture() const {
        return texture;
    }

    std::shared_ptr<Shader> GameObject::GetShader() const {
        return shader;
    }

    void GameObject::Update(float deltaTime) {
        // In a real implementation, this would update the game object based on deltaTime
        // For example, handle animation, movement, AI, etc.
    }

    void GameObject::Render() {
        if (mesh && shader) {
            shader->Use();
            
            // Set the model matrix
            Math::Matrix4 model = GetModelMatrix();
            shader->SetMat4("model", model.elements[0]);
            
            // If we had a texture, bind it
            if (texture) {
                texture->Bind(0);
                shader->SetInt("diffuseTexture", 0);
            }
            
            // Render the mesh
            mesh->Render();
        }
    }

    Math::Matrix4 GameObject::GetModelMatrix() const {
        Math::Matrix4 translation = Math::Matrix4::Translate(position);
        Math::Matrix4 rotationMatrix = Math::Matrix4::Rotate(rotation.y, Math::Vector3(0.0f, 1.0f, 0.0f)); // Y-axis rotation
        rotationMatrix = rotationMatrix * Math::Matrix4::Rotate(rotation.x, Math::Vector3(1.0f, 0.0f, 0.0f)); // X-axis rotation
        rotationMatrix = rotationMatrix * Math::Matrix4::Rotate(rotation.z, Math::Vector3(0.0f, 0.0f, 1.0f)); // Z-axis rotation
        Math::Matrix4 scaleMatrix = Math::Matrix4::Scale(scale);
        
        return translation * rotationMatrix * scaleMatrix;
    }
}