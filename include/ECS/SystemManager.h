#pragma once

#include "ECS.h"
#include <unordered_map>
#include <memory>
#include <set>

namespace Engine {
namespace ECS {
    class ISystem {
    public:
        virtual ~ISystem() = default;
        
        std::set<Entity> entities;
    };

    class SystemManager {
    public:
        template<typename T>
        std::shared_ptr<T> RegisterSystem();

        template<typename T>
        void SetSignature(Signature signature);

        void EntityDestroyed(Entity entity);
        void ComponentAdded(Entity entity, ComponentType component, Signature entitySignature);

        void UpdateEntitySystemMembership(Entity entity, Signature entitySignature);

    private:
        std::unordered_map<const std::type_info*, Signature, std::hash<const std::type_info*>> signatures;
        std::unordered_map<const std::type_info*, std::shared_ptr<ISystem>, std::hash<const std::type_info*>> systems;
    };

    template<typename T>
    std::shared_ptr<T> SystemManager::RegisterSystem() {
        const char* typeName = typeid(T).name();

        std::shared_ptr<T> system = std::make_shared<T>();
        systems[&typeid(T)] = system;
        
        return system;
    }

    template<typename T>
    void SystemManager::SetSignature(Signature signature) {
        const char* typeName = typeid(T).name();

        signatures[&typeid(T)] = signature;
    }

    inline void SystemManager::EntityDestroyed(Entity entity) {
        for (auto const& pair : systems) {
            auto const& system = pair.second;

            bool found = system->entities.find(entity) != system->entities.end();
            if (found) {
                system->entities.erase(entity);
            }
        }
    }

    inline void SystemManager::ComponentAdded(Entity entity, ComponentType component, Signature entitySignature) {
        UpdateEntitySystemMembership(entity, entitySignature);
    }

    inline void SystemManager::UpdateEntitySystemMembership(Entity entity, Signature entitySignature) {
        for (auto const& pair : systems) {
            auto const& type = pair.first;
            auto const& system = pair.second;
            auto const& signature = signatures[type];

            bool isInterested = (signature & entitySignature) == signature;
            
            if (isInterested) {
                system->entities.insert(entity);
            } else {
                system->entities.erase(entity);
            }
        }
    }
}
}