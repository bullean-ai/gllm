#pragma once

#include "EntityManager.h"
#include "ComponentManager.h"
#include "SystemManager.h"

namespace Engine {
namespace ECS {
    class Manager {
    public:
        Manager();

        Entity CreateEntity();
        void DestroyEntity(Entity entity);

        template<typename T>
        void RegisterComponent();

        template<typename T>
        void AddComponent(Entity entity, T component);

        template<typename T>
        T& GetComponent(Entity entity);

        template<typename T>
        void RemoveComponent(Entity entity);

        template<typename T>
        std::shared_ptr<T> RegisterSystem();

        template<typename T>
        void SetSystemSignature(Signature signature);

        void Update(float deltaTime);
        
        Signature GetEntitySignature(Entity entity);
        void SetEntitySignature(Entity entity, Signature signature);

    private:
        std::unique_ptr<EntityManager> entityManager;
        std::unique_ptr<ComponentManager> componentManager;
        std::unique_ptr<SystemManager> systemManager;
    };

    inline Manager::Manager() {
        entityManager = std::make_unique<EntityManager>();
        componentManager = std::make_unique<ComponentManager>();
        systemManager = std::make_unique<SystemManager>();
    }

    inline Entity Manager::CreateEntity() {
        return entityManager->CreateEntity();
    }

    inline void Manager::DestroyEntity(Entity entity) {
        entityManager->DestroyEntity(entity);
        systemManager->EntityDestroyed(entity);
    }

    template<typename T>
    void Manager::RegisterComponent() {
        componentManager->RegisterComponent<T>();
    }

    template<typename T>
    void Manager::AddComponent(Entity entity, T component) {
        componentManager->AddComponent<T>(entity, component);
        
        // Get the signature for this entity and update system membership
        auto signature = GetEntitySignature(entity);
        signature.set(componentManager->GetComponentType<T>(), true);
        SetEntitySignature(entity, signature);
        
        // Notify the system manager about the entity's signature change
        systemManager->UpdateEntitySystemMembership(entity, signature);
    }

    template<typename T>
    T& Manager::GetComponent(Entity entity) {
        return componentManager->GetComponent<T>(entity);
    }

    template<typename T>
    void Manager::RemoveComponent(Entity entity) {
        componentManager->RemoveComponent<T>(entity);
        
        auto signature = GetEntitySignature(entity);
        signature.set(componentManager->GetComponentType<T>(), false);
        SetEntitySignature(entity, signature);
        
        systemManager->UpdateEntitySystemMembership(entity, signature);
    }

    template<typename T>
    std::shared_ptr<T> Manager::RegisterSystem() {
        return systemManager->RegisterSystem<T>();
    }

    template<typename T>
    void Manager::SetSystemSignature(Signature signature) {
        systemManager->SetSignature<T>(signature);
    }

    inline Signature Manager::GetEntitySignature(Entity entity) {
        return entityManager->GetSignature(entity);
    }

    inline void Manager::SetEntitySignature(Entity entity, Signature signature) {
        entityManager->SetSignature(entity, signature);
        systemManager->UpdateEntitySystemMembership(entity, signature);
    }

    inline void Manager::Update(float deltaTime) {
        // For now, just a placeholder - actual system updates would go here
    }
}
}