/*===============================================

    Forr Engine

    File : GPUTypes.hpp
    Role : Unified GPU types for every renderer

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <expected>

#include "Forr/Core/custom_allocators.hpp"
#include "Forr/Core/pointer.hpp"
#include "Forr/Core/string.hpp"
#include "Forr/Core/logging.hpp"

#include "ShaderReflection.hpp"
#include "Shared.hpp"

namespace fe {
    enum class GraphicsBackend : uint8_t {
        OpenGL,
        Vulkan
    };

    // TODO : move this into Core
    static constexpr void hash_combine(std::size_t& seed, std::size_t value) noexcept {
        seed ^= value + 0x9e3779b97f4a7c15 + (seed << 6) + (seed >> 2);
    };

    struct Vertex {
        glm::vec3 position{};
        glm::vec3 normal{};
        glm::vec2 texture_coord{};
        //glm::u16vec4 joints{};
        //glm::vec4    weights{};
        //glm::vec4    tangent{};

        Vertex(const glm::vec3& position)
            : position(position) {}

        Vertex(const glm::vec3& position, const glm::vec3& normal)
            : position(position), normal(normal) {}

        Vertex()  = default;
        ~Vertex() = default;
    };

    using Index = uint32_t; // convert all to uint32_t ( at least for now )

    using Vertices = std::vector<Vertex>;
    using Indices  = std::vector<Index>;

    namespace resource {
        struct ShaderFileData;
        struct Material;
        struct Model;
    } // namespace resource
    class ResourceManager;

    inline static constexpr size_t MAX_COLOR_ATTACHMENTS = 16;

    struct SamplerState {
        enum class Filter : std::uint8_t {
            NONE,
            NEAREST,
            LINEAR
        };
        enum class Wrap : std::uint8_t {
            CLAMP_TO_EDGE,
            MIRRORED_REPEAT,
            REPEAT
        };

        Filter filter{ Filter::LINEAR };
        Filter mip_map_filter{ Filter::LINEAR };
        Wrap   wrap_s{ Wrap::REPEAT };
        Wrap   wrap_t{ Wrap::REPEAT };

        bool operator==(const SamplerState&)const noexcept = default;
    };

    enum class RenderIndexType : uint8_t {
        UNSIGNED_BYTE,
        UNSIGNED_SHORT,
        UNSIGNED_INT,
    };

    enum class ResourceState : uint8_t {
        UNDEFINED,

        // image only
        RENDER_TARGET,
        DEPTH_WRITE,
        DEPTH_READ,

        // buffer only
        VERTEX_BUFFER,
        INDEX_BUFFER,
        CONSTANT_BUFFER,
        INDIRECT_ARGUMENT,

        // universal
        SHADER_READ_ONLY,
        UNORDERED_ACCESS,
        COPY_SRC,
        COPY_DST
    };

    enum class RenderMode : uint8_t {
        POINTS,
        LINES,
        LINE_LOOP,
        LINE_STRIP,
        TRIANGLES,
        TRIANGLE_STRIP,
        TRIANGLE_FAN,
    };

    enum class DepthMode : uint8_t {
        NEVER,
        LESS,
        EQUAL,
        LEQUAL,
        GREATER,
        NOTEQUAL,
        GEQUAL,
        ALWAYS
    };

    enum class CullMode : uint8_t {
        NONE,
        FRONT,
        BACK,
        FRONT_AND_BACK
    };

    struct PipelineFlags {
        RenderMode render_mode{ RenderMode::TRIANGLES };

        bool      depth_test_enable{ true };
        DepthMode depth_mode{ DepthMode::LESS };

        bool     cull_enable{ true };
        CullMode cull_mode{ CullMode::NONE };
    };

    struct VertexLayout {
        // TODO : there is nothing yet. I don't know what to do with this.
        // There are a few options :
        // - create some 'unified' vertex layout - I don't like this idea
        // - somehow switch vertex layout at runtime - I don't know how to do this
        // - ...
        // For now I'm just leaving this hardcoded
    };

    // forward declaration
    namespace render_graph {
        // 'resource' in render graph is an image or buffer
        // and they should be separated but able to be unified via packing the 'fe::pointer<>'
        using resource_handle     = uint32_t;
        using resource_generation = uint32_t;
        using resource_packed     = uint64_t;
    } // namespace render_graph

    namespace graphics {
        struct ParameterDesc {
            shader::DescriptorType descriptor_type{ shader::DescriptorType::UNKNOWN };
            uint8_t                stage_flags{};
            bool                   is_bindless{};
            uint32_t               array_size{ 1 };
            uint32_t               size{};
            uint32_t               set{};
            uint32_t               binding{};

            enum class ConversionErrors : uint8_t {
                FAILED_TO_FIND_DESCRIPTOR,
                FAILED_TO_GET_SHADER_FILE_DATA_RESOURCE
            };

            constexpr static ParameterDesc from(const shader::ReflectedDescriptor& descriptor_layout) {
                ParameterDesc desc{};

                desc.descriptor_type = descriptor_layout.descriptor_type;
                desc.stage_flags     = descriptor_layout.stage_flags;
                desc.is_bindless     = descriptor_layout.is_bindless;
                desc.array_size      = descriptor_layout.data.array_size;
                desc.size            = descriptor_layout.data.size;
                desc.set             = descriptor_layout.set;
                desc.binding         = descriptor_layout.binding;

                return desc;
            }

            constexpr static std::expected<ParameterDesc, ConversionErrors> from(fe::hashed_string_view                          descriptor_name,
                                                                                 const std::vector<shader::ReflectedDescriptor>& descriptor_layouts) {
                auto it = std::ranges::find_if(descriptor_layouts, [descriptor_name](const auto& e) -> bool {
                    return e.data.name == descriptor_name;
                });
                if (it == descriptor_layouts.end()) {
                    return std::unexpected{ ConversionErrors::FAILED_TO_FIND_DESCRIPTOR };
                }

                return ParameterDesc::from(*it);
            }
        };

        enum class ParameterSpecializationErrors : uint8_t {
            COMPOSED_PROGRAM_WAS_NULLPTR,
            WRONG_NUMBER_OF_SPECIALIZATION_PARAMETERS,
            FAILED_TO_SPECIALIZE,
            SERIALIZED_DATA_WAS_NULLPTR,
            FAILED_TO_EXTRACT_SERIALIZED_DATA,
            FAILED_TO_LINK,
            NOTHING_TO_SPECIALIZE
        };

        enum class ParameterCreationErrors : uint8_t {
            FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR,
            UNSUPPORTED_DESCRIPTOR_TYPE,
            MAPPED_MEMORY_WAS_NULLPTR
        };

        struct ParameterHandleFields {
            uint8_t set{ std::numeric_limits<uint8_t>::max() };
            uint8_t binding{ std::numeric_limits<uint8_t>::max() };

            FORR_NODISCARD static constexpr ParameterHandleFields operator()(const ParameterDesc& desc) noexcept {
                return { static_cast<uint8_t>(desc.set),
                         static_cast<uint8_t>(desc.binding) };
            }
        };

        struct ParameterHandlePacker {
            // [index 4 bytes] [generation 2 bytes] [set 1 byte] [binding 1 byte] -> 8 byte together
            FORR_NODISCARD static constexpr uint64_t operator()(uint32_t index, uint16_t generation, ParameterHandleFields fields) noexcept {
                return (static_cast<uint64_t>(index) << 32) |
                       (static_cast<uint64_t>(generation) << 16) |
                       (static_cast<uint64_t>(fields.set) << 8) |
                       static_cast<uint64_t>(fields.binding);
            }
        };

        struct ParameterHandleUnpacker {
            // 8 byte together --> [index 4 bytes] [generation 2 bytes] [set 1 byte] [binding 1 byte]
            FORR_NODISCARD static constexpr std::tuple<uint32_t, uint16_t, ParameterHandleFields> operator()(uint64_t packed) noexcept {
                uint32_t index      = static_cast<uint32_t>(packed >> 32);
                uint16_t generation = static_cast<uint16_t>((packed >> 16) & 0xFFFF);

                ParameterHandleFields fields{};
                fields.set     = static_cast<uint8_t>((packed >> 8) & 0xFF);
                fields.binding = static_cast<uint8_t>(packed & 0xFF);

                return { index, generation, fields };
            }
        };

        using ParameterHandle = fe::pointer<struct ParameterTag,    // a tag to define that this handle works with parameters
                                            uint32_t,               // index                   ( 32 bytes )
                                            uint16_t,               // generation              ( 16 bytes )
                                            uint64_t,               // packed aka all together ( 64 bytes )
                                            ParameterHandleFields>; //                         ( 16 bytes )

        struct PipelineDesc {
            fe::PipelineFlags pipeline_flags{};

            std::vector<fe::pointer<resource::ShaderFileData>> shader_file_data_ptrs{};

            std::vector<fe::hashed_string>   entry_points{};
            std::vector<fe::hashed_string>   descriptor_sets{}; // TODO : why do we need this ?
            std::optional<fe::hashed_string> push_constants{};  // TODO : why do we need this ?

            std::optional<shader::ProgramSpecialization> specialization{};
        };

        enum class PipelineCreationErrors : uint8_t {
            ERROR,
            // TODO : fill this up
        };

        using PipelineHandle = fe::pointer<struct PipelineTag>; // a tag to define that this handle works with pipelines

        // this handle is shared between imported assets and render graph images
        using TextureHandle = uint64_t;
        // this handle is used only by render graph
        using BufferHandle = fe::pointer<struct BufferTag,
                                         render_graph::resource_handle,
                                         render_graph::resource_generation,
                                         render_graph::resource_packed>;

        using MeshHandle = fe::pointer<struct MeshTag>;

        using TextureBindlessHandle = uint64_t;
        enum class TextureBindlessHandleGettingErrors : uint8_t {
            GRAPHICS_TEXTURE_HANDLE_WAS_INVALID,
            GRAPHICS_TEXTURE_WAS_NULLPTR,
            BACKEND_DOESNT_SUPPORT_BINDLESS_TEXTURES,
            // TODO : thinking about adding 'bindless handle was null'
        };

    } // namespace graphics

    struct TextureBindingRequest {
        graphics::TextureHandle gpu_handle{};
        uint32_t                metadata_index{};
        uint32_t                sampler_id{};
    };

    struct RenderItem {
        fe::RenderMode render_mode{};

        uint32_t index_count{};
        uint32_t index_offset{};
        uint32_t instance_count{ 1 };
        int32_t  base_vertex{};
        uint32_t base_instance{};

        uint64_t sort_key{};

        fe::graphics::PipelineHandle pipeline_handle{};
        fe::graphics::MeshHandle     mesh_handle{};
    };
} // namespace fe

namespace std {
    template<>
    struct hash<fe::SamplerState> {
        constexpr std::size_t operator()(const fe::SamplerState& sampler_state) const noexcept {
            size_t seed{};

            fe::hash_combine(seed, std::hash<uint8_t>{}(static_cast<uint8_t>(sampler_state.filter)));
            fe::hash_combine(seed, std::hash<uint8_t>{}(static_cast<uint8_t>(sampler_state.mip_map_filter)));
            fe::hash_combine(seed, std::hash<uint8_t>{}(static_cast<uint8_t>(sampler_state.wrap_s)));
            fe::hash_combine(seed, std::hash<uint8_t>{}(static_cast<uint8_t>(sampler_state.wrap_t)));

            return seed;
        }
    };
} // namespace std
