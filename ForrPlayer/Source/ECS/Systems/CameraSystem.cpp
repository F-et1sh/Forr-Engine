/*===============================================

    Forr Engine

    File : CameraSystem.cpp
    Role : calculates 'ViewProjection' via 'Camera' and 'LocalToWorld'

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/ECS/Systems/CameraSystem.hpp"

#define ENTT_API_EXPORT
#include <entt/entt.hpp>

void fe::CameraSystem::Initialize(fe::context& context, CameraSystemData& data) {
    data.dirty_storage.bind(data.registry.registry_unsafe());

    fe::bind_related_component<component::ViewProjection, // related component
                               component::Camera,         // main component
                               component::LocalToWorld>   // affected by component
        (data.dirty_storage);
}

void fe::CameraSystem::Update(fe::context& context, CameraSystemData& data) {
    for (auto [entity, camera_component, local_to_world_component] : data.dirty_storage.view<component::Camera, component::LocalToWorld>().each()) {
        if (!data.registry.valid(entity)) {
            continue;
        }

        component::ViewProjection view_projection_component{};

        std::visit([&view_projection_component](auto&& camera_settigs) {
            using T = std::decay_t<decltype(camera_settigs)>;
            if constexpr (std::is_same_v<T, component::Camera::PerspectiveSettings>) {
                view_projection_component.projection = glm::perspective(camera_settigs.fov,
                                                                        camera_settigs.aspect_ratio,
                                                                        camera_settigs.near_plane,
                                                                        camera_settigs.far_plane);
            }
            else if constexpr (std::is_same_v<T, component::Camera::OrthographicSettings>) {
                view_projection_component.projection = glm::ortho(camera_settigs.left,
                                                                  camera_settigs.right,
                                                                  camera_settigs.bottom,
                                                                  camera_settigs.top,
                                                                  camera_settigs.near_plane,
                                                                  camera_settigs.far_plane);
            }
        },
                   camera_component.camera_settings);

        view_projection_component.view            = glm::inverse(local_to_world_component.matrix);
        view_projection_component.view_projection = view_projection_component.projection * view_projection_component.view;

        data.registry.emplace_or_replace<component::ViewProjection>(entity, view_projection_component);
    }

    data.dirty_storage.clear();
}

void fe::CameraSystem::Release(fe::context& context, CameraSystemData& data) {
    fe::unbind_related_component<component::ViewProjection, // related component
                                 component::Camera,         // main component
                                 component::LocalToWorld>   // affected by component
        (data.dirty_storage);
}
