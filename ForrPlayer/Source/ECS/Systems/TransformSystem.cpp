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
    for (auto entity : data.dirty_storage) {
        const component::Transform& transform_component = data.registry.get<component::Transform>(entity);

        component::LocalToWorld local_to_world_component{};

        glm::mat4 rotation              = glm::toMat4(transform_component.rotation);
        local_to_world_component.matrix = glm::translate(glm::mat4(1.0f), transform_component.position) *
                                          rotation *
                                          glm::scale(glm::mat4(1.0f), transform_component.scale);

        data.registry.emplace_or_replace<component::LocalToWorld>(entity, local_to_world_component);
    }
    data.dirty_storage.clear();
}

void fe::TransformSystem::Release(fe::context& context, TransformSystemData& data) {
    fe::unbind_related_component<component::LocalToWorld, component::Transform>(data.dirty_storage);
}
