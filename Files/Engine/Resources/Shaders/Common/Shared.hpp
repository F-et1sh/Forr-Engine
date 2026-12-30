#pragma once

namespace fe {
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
#define SLANG_ROW_MAJOR

    using float2   = glm::vec2;
    using float3   = glm::vec3;
    using float4   = glm::vec4;
    using uint     = uint32_t;
    using uint2    = glm::uvec2;
    using float4x4 = glm::mat4;
#else
#define SLANG_PUBLIC public
#define SLANG_ROW_MAJOR row_major
#endif

    SLANG_PUBLIC struct GlobalData {
        SLANG_PUBLIC SLANG_ROW_MAJOR float4x4 view;
        SLANG_PUBLIC SLANG_ROW_MAJOR float4x4 projection;
    };

    SLANG_PUBLIC struct GPUInstanceData {
        SLANG_PUBLIC uint matrix_id;
        SLANG_PUBLIC uint material_offset;
    };

    SLANG_PUBLIC struct SpriteMaterialData {
        SLANG_PUBLIC uint   texture_handle;
        SLANG_PUBLIC float4 color;
    };

    SLANG_PUBLIC struct PBRMaterialData {
        SLANG_PUBLIC uint2  albedo_handle;
        SLANG_PUBLIC uint2  normal_handle;
        SLANG_PUBLIC uint2  orm_handle;
        SLANG_PUBLIC float4 base_color;
        SLANG_PUBLIC float  roughness_factor;
        SLANG_PUBLIC float  metallic_factor;
    };

    SLANG_PUBLIC struct TextureMetadata {
        // Texture2DArray index in OpenGL
        // bindless teture index in Vulkan
        SLANG_PUBLIC uint bucket_unit;
        // layer index in Texture2DArray in OpenGL
        // 0 in Vulkan
        SLANG_PUBLIC uint layer_index;
        // texture uv in atlas in OpenGL
        // float2(1, 1) in Vulkan
        SLANG_PUBLIC float2 uv_scale;
    };
} // namespace fe
