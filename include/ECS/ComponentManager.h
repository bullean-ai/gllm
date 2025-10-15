#pragma once

#include "ECS.h"
#include <unordered_map>
#include <memory>

namespace Engine {
namespace ECS {
    class IComponent {
    public:
        virtual ~IComponent() = default;
    };

    template<typename T>
    class Component : public IComponent {
    public:
        static ComponentType GetTypeId() {
            static ComponentType id = nextTypeId++;
            return id;
        }

    private:
        static ComponentType nextTypeId;
    };

    template<typename T>
    ComponentType Component<T>::nextTypeId = 0;

    class ComponentManager {
    public:
        template<typename T>
        void RegisterComponent();

        template<typename T>
        ComponentType GetComponentType();

        template<typename T>
        void AddComponent(Entity entity, T component);

        template<typename T>
        T& GetComponent(Entity entity);

        template<typename T>
        void RemoveComponent(Entity entity);

        void EntityDestroyed(Entity entity);

    private:
        std::unordered_map<ComponentType, std::unique_ptr<struct IComponentArray>, std::hash<ComponentType>> componentArrays;
        std::unordered_map<const std::type_info*, ComponentType> componentTypes;
        ComponentType nextComponentType = 0;

        template<typename T>
        struct ComponentArray {
            std::unordered_map<Entity, T> entityComponentMap;
        };
    };

    template<typename T>
    void ComponentManager::RegisterComponent() {
        const char* typeName = typeid(T).name();

        if (componentTypes.find(&typeid(T)) != componentTypes.end()) {
            // Component already registered
            return;
        }

        componentTypes[&typeid(T)] = nextComponentType;
        componentArrays[nextComponentType] = std::make_unique<ComponentArray<T>>();
        nextComponentType++;
    }

    template<typename T>
    ComponentType ComponentManager::GetComponentType() {
        return componentTypes[&typeid(T)];
    }

    template<typename T>
    void ComponentManager::AddComponent(Entity entity, T component) {
        auto& componentArray = static_cast<ComponentArray<T>&>(*componentArrays[GetComponentType<T>()]);
        componentArray.entityComponentMap[entity] = component;
    }

    template<typename T>
    T& ComponentManager::GetComponent(Entity entity) {
        auto& componentArray = static_cast<ComponentArray<T>&>(*componentArrays[GetComponentType<T>()]);
        return componentArray.entityComponentMap[entity];
    }

    template<typename T>
    void ComponentManager::RemoveComponent(Entity entity) {
        auto& componentArray = static_cast<ComponentArray<T>&>(*componentArrays[GetComponentType<T>()]);
        componentArray.entityComponentMap.erase(entity);
    }

    inline void ComponentManager::EntityDestroyed(Entity entity) {
        for (auto const& pair : componentArrays) {
            auto const& component = pair.second;
            // TODO: Remove entity from each component array
        }
    }
}
}