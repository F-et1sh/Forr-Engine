/*===============================================

    Forr Engine

    File : RelationshipSystem.hpp
    Role : automatically destroys children if their parent is removed

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/ECS/Components.hpp"
#include "Forr/Graphics/IRenderer.hpp"

#include "Forr/ECS/Scene.hpp"

namespace fe {
    struct RelationshipSystemData {
        ReactiveRegistry     registry;
        ReactiveDirtyStorage dirty_storage{};

        RelationshipSystemData(entt::registry& registry) : registry(registry) {}
    };

    struct FORR_API RelationshipSystem {
    public:
        static void Initialize(fe::context& context, RelationshipSystemData& data);
        static void Update(fe::context& context, RelationshipSystemData& data);
        static void Release(fe::context& context, RelationshipSystemData& data);
    };
} // namespace fe
