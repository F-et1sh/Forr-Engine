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
    using uint = uint32_t;
#else
#ifdef SLANG_PUBLIC
#undef SLANG_PUBLIC
#endif
#define SLANG_PUBLIC public
#endif

namespace fe {
    // TODO : remove
    // this structure only helps to calculate offsets while loading glTF model
    // you don't have to create structures like this, if you want to create your own material
    SLANG_PUBLIC struct GPUPBRMaterial {
        SLANG_PUBLIC uint2 base_color_texture_handle;
    };

    SLANG_PUBLIC struct GPUInstanceData {
        SLANG_PUBLIC uint2 matrix_id;
        SLANG_PUBLIC uint2 material_id;
    };
} // namespace fe
