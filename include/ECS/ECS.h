#pragma once

#include <vector>
#include <memory>
#include <unordered_map>
#include <typeindex>
#include <bitset>

namespace Engine {
    namespace ECS {
        using Entity = std::size_t;
        const Entity MAX_ENTITIES = 10000;

        using ComponentType = std::size_t;
        const ComponentType MAX_COMPONENTS = 32;

        using Signature = std::bitset<MAX_COMPONENTS>;
        
        // Forward declarations
        class ComponentManager;
        class EntityManager;
        class SystemManager;
        class Manager;
    }
}