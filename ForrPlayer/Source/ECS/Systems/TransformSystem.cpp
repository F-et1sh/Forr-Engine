/*===============================================

    Forr Engine

    File : TransformSystem.cpp
    Role : calculates 'LocalToWorldComponent' via 'TransformComponent'

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/ECS/Systems/TransformSystem.hpp"

#define ENTT_API_EXPORT
#include <entt/entt.hpp>

void fe::TransformSystem::Initialize(fe::context& context, TransformSystemData& data) {
    data.dirty_storage.bind(data.registry.registry_unsafe());
    fe::bind_related_component<component::LocalToWorld, component::Transform>(data.dirty_storage);
}

void fe::TransformSystem::Update(fe::context& context, TransformSystemData& data) {
    auto has_dirty_ancestor = [&](entt::entity entity) -> bool {
        const auto* relationship_component = data.registry.try_get<component::Relationship>(entity);
        while (relationship_component && relationship_component->parent != entt::null) {
            if (data.dirty_storage.contains(relationship_component->parent)) {
                return true;
            }
            relationship_component = data.registry.try_get<component::Relationship>(relationship_component->parent);
        }
        return false;
    };

    for (auto entity : data.dirty_storage) {
        if (!data.registry.valid(entity) || has_dirty_ancestor(entity)) {
            continue;
        }

        const component::Relationship* relationship_component = data.registry.try_get<component::Relationship>(entity);
        component::LocalToWorld        parent_local_to_world{ glm::mat4(1.0f) };
        if (relationship_component && relationship_component->parent != entt::null) {

            if (const auto* existing_parent_local_to_world = data.registry.try_get<component::LocalToWorld>(relationship_component->parent)) {
                parent_local_to_world = *existing_parent_local_to_world;
            }
        }

        auto local_to_world_component = TransformSystem::updateLocalToWorld(entity, data.registry, parent_local_to_world);
        if (relationship_component) {
            TransformSystem::updateChildrenRecursively(entity, data.registry, local_to_world_component);
        }
    }
    data.dirty_storage.clear();
}

void fe::TransformSystem::Release(fe::context& context, TransformSystemData& data) {
    fe::unbind_related_component<component::LocalToWorld, component::Transform>(data.dirty_storage);
}

fe::component::LocalToWorld fe::TransformSystem::updateLocalToWorld(entt::entity                   entity,
                                                                    ReactiveRegistry&              registry,
                                                                    const component::LocalToWorld& parent_local_to_world) {
    const component::Transform* transform_component = registry.try_get<component::Transform>(entity);
    if (!transform_component || !registry.valid(entity)) {
        return parent_local_to_world;
    }

    component::LocalToWorld local_to_world_component{ parent_local_to_world.matrix };

    glm::mat4 rotation = glm::toMat4(transform_component->rotation);
    local_to_world_component.matrix *= glm::translate(glm::mat4(1.0f), transform_component->position) *
                                       rotation *
                                       glm::scale(glm::mat4(1.0f), transform_component->scale) *
                                       glm::translate(glm::mat4(1.0f), glm::vec3(0.5f) - transform_component->pivot);

    registry.emplace_or_replace<component::LocalToWorld>(entity, local_to_world_component);

    return local_to_world_component;
}

void fe::TransformSystem::updateChildrenRecursively(entt::entity                   parent,
                                                    ReactiveRegistry&              registry,
                                                    const component::LocalToWorld& parent_local_to_world) {
    if (!registry.valid(parent)) {
        return;
    }

    component::Relationship::run_for_all_children([&parent_local_to_world, &registry](entt::entity child, const component::Relationship& child_relationship_component) {
        auto child_local_to_world_component = TransformSystem::updateLocalToWorld(child, registry, parent_local_to_world);
        TransformSystem::updateChildrenRecursively(child, registry, child_local_to_world_component);
    },
                                                  parent,
                                                  registry.registry_unsafe());
}
