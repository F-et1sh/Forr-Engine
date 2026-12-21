/*===============================================

    Forr Engine

    File : TransformSystem.hpp
    Role : calculates 'fe::component::LocalToWorld' via 'fe::component::Transform'

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/ECS/Components.hpp"
#include "Forr/Graphics/IRenderer.hpp"

#include "Forr/ECS/Scene.hpp"

namespace fe {
    struct TransformSystemData {
        ReactiveRegistry     registry;
        ReactiveDirtyStorage dirty_storage{};

        TransformSystemData(entt::registry& registry) : registry(registry) {}
    };

    struct FORR_API TransformSystem {
    public:
        static void Initialize(fe::context& context, TransformSystemData& data);
        static void Update(fe::context& context, TransformSystemData& data);
        static void Release(fe::context& context, TransformSystemData& data);

    private:
        static component::LocalToWorld updateLocalToWorld(entt::entity                   entity,
                                                          ReactiveRegistry&              registry,
                                                          const component::LocalToWorld& parent_local_to_world = { glm::mat4(1.0f) });
        static void                    updateChildrenRecursively(entt::entity                   parent,
                                                                 ReactiveRegistry&              registry,
                                                                 const component::LocalToWorld& parent_local_to_world = { glm::mat4(1.0f) });
    };
} // namespace fe
