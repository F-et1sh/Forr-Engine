/*===============================================

    Forr Engine

    File : CameraSystem.hpp
    Role : calculates 'ViewProjectionComponent' via 'CameraComponent' and 'TransformComponent'

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/ECS/Components.hpp"
#include "Forr/Graphics/IRenderer.hpp"

#include "Forr/ECS/Scene.hpp"

namespace fe {
    struct CameraSystemData {
        ReactiveRegistry     registry;
        ReactiveDirtyStorage dirty_storage{};

        CameraSystemData(entt::registry& registry) : registry(registry) {}
    };

    struct FORR_API CameraSystem {
    public:
        static void Initialize(fe::context& context, CameraSystemData& data);
        static void Update(fe::context& context, CameraSystemData& data);
        static void Release(fe::context& context, CameraSystemData& data);
    };
} // namespace fe
