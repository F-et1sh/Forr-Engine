/*===============================================

    Forr Engine

    File : Shared.hpp
    Role : structures that needed in CPU and GPU.
            this file is going to be copied to 'Files\Engine\Resources\Shaders\Common'
            to be accessed via the shaders

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once

#ifdef __cplusplus

#define GLM_FORCE_INTRINSICS
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#define SLANG_PUBLIC
    using float2 = glm::vec2;
    using float3 = glm::vec3;
    using float4 = glm::vec4;
    using uint2  = glm::uvec2;
#else
#define SLANG_PUBLIC public
#endif

namespace fe {
    //#pragma pack(push, 1) // disabled for now
    struct Vertex {
        float3 position{};
        float3 normal{};
        float2 texture_coord{};
        //glm::u16vec4 joints{};
        //glm::vec4    weights{};
        //glm::vec4    tangent{};

        Vertex(const float3& position)
            : position(position) {}

        Vertex(const float3& position, const float3& normal)
            : position(position), normal(normal) {}

        Vertex()  = default;
        ~Vertex() = default;
    };

    // TODO : remove
    struct alignas(16) GPULight {
        //uint32_t type{};

        //float range{};
        //float inner_cone{};
        //float outer_cone{};

        float4 position{};
        float4 direction{};
        float4 color_intensity{};
    };

    // TODO : remove
    // this structure only helps to calculate offsets while loading glTF model
    // you don't have to create structures like this, if you want to create your own material
    struct alignas(16) GPUPBRMaterial {
        uint64_t base_color_texture_handle{};
    };

    struct GPUInstanceData {
        uint64_t matrix_id{};
        uint64_t material_id{};
    };
} // namespace fe
