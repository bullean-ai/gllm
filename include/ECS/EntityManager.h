#pragma once

#include "ECS.h"
#include <queue>

namespace Engine {
namespace ECS {
    class EntityManager {
    public:
        EntityManager();

        Entity CreateEntity();
        void DestroyEntity(Entity entity);

        void Reset();
        
        Signature GetSignature(Entity entity);
        void SetSignature(Entity entity, Signature signature);

        static Entity GetLivingEntityCount() { return livingEntityCount; }

    private:
        std::queue<Entity> availableEntities;
        Signature entitySignatures[MAX_ENTITIES];
        static Entity livingEntityCount;
    };

    inline EntityManager::EntityManager() {
        for (Entity entity = 0; entity < MAX_ENTITIES; entity++) {
            availableEntities.push(entity);
        }
        livingEntityCount = 0;
    }

    inline Entity EntityManager::CreateEntity() {
        Entity id = availableEntities.front();
        availableEntities.pop();

        livingEntityCount++;
        return id;
    }

    inline void EntityManager::DestroyEntity(Entity entity) {
        entitySignatures[entity].reset();

        availableEntities.push(entity);
        livingEntityCount--;
    }

    inline Signature EntityManager::GetSignature(Entity entity) {
        return entitySignatures[entity];
    }

    inline void EntityManager::SetSignature(Entity entity, Signature signature) {
        entitySignatures[entity] = signature;
    }

    inline void EntityManager::Reset() {
        for (Entity entity = 0; entity < MAX_ENTITIES; entity++) {
            availableEntities.push(entity);
        }
        
        livingEntityCount = 0;
    }

    inline Entity EntityManager::livingEntityCount = 0;
}
}