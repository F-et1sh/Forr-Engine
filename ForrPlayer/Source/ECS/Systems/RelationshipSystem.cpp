/*===============================================

    Forr Engine

    File : RelationshipSystem.cpp
    Role : automatically destroys children if their parent is removed

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/ECS/Systems/RelationshipSystem.hpp"

#define ENTT_API_EXPORT
#include <entt/entt.hpp>

void fe::RelationshipSystem::Initialize(fe::context& context, RelationshipSystemData& data) {
    data.dirty_storage.bind(data.registry.registry_unsafe());

    fe::bind_to_destroy_of<component::Relationship>(data.dirty_storage);
}

void fe::RelationshipSystem::Update(fe::context& context, RelationshipSystemData& data) {
    for (const auto& [parent] : data.dirty_storage.view().each()) {
        if (!data.registry.valid(parent)) {
            continue;
        }

        component::Relationship::run_for_all_children([&](entt::entity child) {
            data.registry.registry_unsafe().destroy(child);
        },
                                                      parent,
                                                      data.registry.registry_unsafe());
    }

    data.dirty_storage.clear();
}

void fe::RelationshipSystem::Release(fe::context& context, RelationshipSystemData& data) {
    fe::unbind_from_destroy_of<component::Relationship>(data.dirty_storage);
}
