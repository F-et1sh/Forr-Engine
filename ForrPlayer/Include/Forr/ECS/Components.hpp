/*===============================================

    Forr Engine

    File : Components.hpp
    Role : ECS ( Entity System ) components.
        All structures here must be POD - this ECS is data-oriented.

        TODO : think about adding that "DOD fe::component::Transform --> OOP fe::TransformComponent" like in Resource Management system

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <variant>

#include "Forr/Core/pointer.hpp"
#include "Forr/Core/tuple.hpp"
#include "Forr/ResourceManagement/Resources.hpp"

#ifdef FORRENGINE_EXPORTS
#define ENTT_API_EXPORT
#else
#define ENTT_API_IMPORT
#endif

#include <entt/entt.hpp>

namespace fe::component {
    struct Transform {
        glm::vec3 position{};
        glm::quat rotation{ 1.0f, 0.0f, 0.0f, 0.0f };
        glm::vec3 scale{ 1.0f, 1.0f, 1.0f };
    };

    struct LocalToWorld {
        glm::mat4 matrix{};
    };

    struct Camera {
        struct PerspectiveSettings {
            float fov{};
            float aspect_ratio{};

            float near_plane{};
            float far_plane{};
        };

        struct OrthographicSettings {
            float left{};
            float right{};
            float bottom{};
            float top{};

            float near_plane{};
            float far_plane{};
        };

        std::variant<PerspectiveSettings,
                     OrthographicSettings>
             camera_settings{};
        bool is_primary{};
    };

    struct ViewProjection {
        glm::mat4 projection{};
        glm::mat4 view{};
        glm::mat4 view_projection{};
    };

    struct Relationship {
        std::size_t  children_count{ 0 };
        entt::entity first_child{ entt::null };
        entt::entity previous_sibling{ entt::null };
        entt::entity next_sibling{ entt::null };
        entt::entity parent{ entt::null };

        static bool attach_child_to_parent(entt::entity child, entt::entity parent, entt::registry& registry) {
            if (child == parent ||
                child == entt::null ||
                parent == entt::null ||
                !registry.valid(child) ||
                !registry.valid(parent)) {
                return false;
            }

            const auto& child_relationship_component  = registry.get_or_emplace<Relationship>(child);
            const auto& parent_relationship_component = registry.get_or_emplace<Relationship>(parent);

            if (child_relationship_component.parent == parent) {
                return false;
            }

            for (entt::entity ancestor = parent_relationship_component.parent; ancestor != entt::null;) {
                if (ancestor == child) {
                    return false;
                }
                const auto* ancestor_relationship_component = registry.try_get<Relationship>(ancestor);
                ancestor                                    = ancestor_relationship_component ? ancestor_relationship_component->parent : entt::null;
            }

            if (child_relationship_component.parent != entt::null) {
                detach_child_from_parent(child, registry);
            }

            const entt::entity old_first = parent_relationship_component.first_child;
            registry.patch<Relationship>(child, [parent, old_first](Relationship& child_relationship_component) {
                child_relationship_component.parent           = parent;
                child_relationship_component.previous_sibling = entt::null;
                child_relationship_component.next_sibling     = old_first;
            });

            if (old_first != entt::null) {
                registry.patch<Relationship>(old_first, [child](Relationship& old_first_relationship_component) {
                    old_first_relationship_component.previous_sibling = child;
                });
            }

            registry.patch<Relationship>(parent, [child](Relationship& parent_relationship_component) {
                parent_relationship_component.first_child = child;
                parent_relationship_component.children_count++;
            });

            return true;
        }

        static bool detach_child_from_parent(entt::entity child, entt::registry& registry) {
            if (child == entt::null || !registry.valid(child)) {
                return false;
            }

            const auto* child_relationship_component = registry.try_get<Relationship>(child);
            if (!child_relationship_component || child_relationship_component->parent == entt::null) {
                return false;
            }

            const entt::entity parent           = child_relationship_component->parent;
            const entt::entity previous_sibling = child_relationship_component->previous_sibling;
            const entt::entity next_sibling     = child_relationship_component->next_sibling;

            if (previous_sibling != entt::null) {
                registry.patch<Relationship>(previous_sibling, [next_sibling](Relationship& previous_sibling_relationship_component) {
                    previous_sibling_relationship_component.next_sibling = next_sibling;
                });
            }
            else if (registry.valid(parent) && registry.all_of<Relationship>(parent)) {
                registry.patch<Relationship>(parent, [next_sibling](Relationship& parent_relationship_component) {
                    parent_relationship_component.first_child = next_sibling;
                });
            }

            if (next_sibling != entt::null) {
                registry.patch<Relationship>(next_sibling, [previous_sibling](Relationship& next_sibling_relationship_component) {
                    next_sibling_relationship_component.previous_sibling = previous_sibling;
                });
            }

            if (registry.valid(parent) && registry.all_of<Relationship>(parent)) {
                registry.patch<Relationship>(parent, [](Relationship& parent_relationship_component) {
                    if (parent_relationship_component.children_count > 0) {
                        parent_relationship_component.children_count--;
                    }
                });
            }

            registry.patch<Relationship>(child, [](Relationship& child_relationship_component) {
                child_relationship_component.parent           = entt::null;
                child_relationship_component.previous_sibling = entt::null;
                child_relationship_component.next_sibling     = entt::null;
            });

            return true;
        }
    };

    // TODO remove
    struct Light {
        glm::mat4 transform{}; // temp

        Light(const glm::mat4& transform)
            : transform(transform) {}

        Light() = default;
    };

    struct Model {
        fe::pointer<resource::Model> model_ptr{};

        Model(fe::pointer<resource::Model> model_ptr) : model_ptr(model_ptr) {}
        Model() = default;
    };

#define FORR_COMPONENTS_LIST(X) \
    X(Transform)                \
    X(LocalToWorld)             \
    X(Camera)                   \
    X(ViewProjection)           \
    X(Light)                    \
    X(Model)

#define FORR_GENERATE_COMPONENTS_TUPLE(COMPONENT_NAME) COMPONENT_NAME,
    using AllComponents = fe::tuple_remove_last_element_t<FORR_COMPONENTS_LIST(FORR_GENERATE_COMPONENTS_TUPLE) void>;
#undef FORR_GENERATE_COMPONENTS_TUPLE

} // namespace fe::component
