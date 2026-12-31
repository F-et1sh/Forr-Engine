/*===============================================

    Forr Engine

    File : IRenderer.hpp
    Role : Renderer interface

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <expected>
#include <string>

#include "Forr/Graphics/Shared.hpp"
#include "Forr/Platform/IPlatformSystem.hpp"
#include "Forr/ResourceManagement/ResourceManager.hpp"
#include "RenderGraph.hpp"

namespace fe {
    struct RendererDesc {
        PlatformBackend platform_backend{};
        GraphicsBackend graphics_backend{};

        bool validation_enabled = true;

        std::string application_name{};
        WindowDesc  primary_window_desc{};

        RendererDesc()  = default;
        ~RendererDesc() = default;
    };

    struct DrawCommand {
        uint32_t index_count{};
        uint32_t index_offset{};
        uint32_t instance_index{};

        uint64_t sort_key{};

        // TODO : change this to fe::pointer<>
        graphics::MeshHandle                mesh_handle{};
        fe::pointer<fe::resource::Material> material_ptr{};

        DrawCommand()  = default;
        ~DrawCommand() = default;
    };

    // TODO : remove this
    //struct RenderPacket {
    //    std::vector<glm::mat4>   object_transforms{};
    //    std::vector<DrawCommand> draw_commands{};
    //    std::vector<GPULight>    lights{};
    //
    //    glm::mat4 projection_matrix{};
    //    glm::mat4 view_matrix{};
    //
    //    RenderPacket()  = default;
    //    ~RenderPacket() = default;
    //};

    // TODO : make it changeable dynamically and remove this
    constexpr inline static size_t MAX_CONCURRENT_FRAMES = 2;

    // TODO : think about moving this somewhere else
    enum class TextureMetadataCreatingError : uint8_t {
        TEXTURE_RESOURCE_HANDLE_WAS_INVALID,
        TEXTURE_RESOURCE_WAS_NULLPTR,
        TEXTURE_BUCKET_WASNT_FOUND
    };

    // if you want to add some variable here, use static method IRenderer::Create()
    // the member should be appended to the devired class, not here
    class FORR_API IRenderer {
    public:
        virtual ~IRenderer() = default;

        // TODO : make 'resource_manager' optional
        FORR_NODISCARD static std::unique_ptr<IRenderer> Create(const RendererDesc& desc,
                                                                IPlatformSystem&    platform_system,
                                                                WindowHandle        primary_window_handle,
                                                                ResourceManager&    resource_manager);
        // temp
        virtual void StartShadowPassTemp() = 0;
        virtual void EndShadowPassTemp()   = 0;

        FORR_NODISCARD virtual RenderGraphBindings CreateRenderGraphResources(const RenderGraphCompileResult& compile_result) = 0;

        FORR_NODISCARD static std::expected<graphics::ParameterDesc, graphics::ParameterSpecializationErrors>
        BuildSpecializedParameterDesc(const shader::ReflectedDescriptor&                 reflected_descriptor,
                                      const std::vector<shader::SpecializationArgument>& specialization_arguments,
                                      const resource::ShaderFileData&                    shader_file_data);
        // @brief create a buffer ( SSBO/UBO ) via its reflected data
        //
        // @returns fe::ParameterHandle is a variable that can be used in fe::IRenderer::BindBuffer() or fe::IRenderer::WriteParameter()
        FORR_NODISCARD virtual std::expected<graphics::ParameterHandle, graphics::ParameterCreationErrors>
        CreateParameter(const graphics::ParameterDesc& parameter_desc) = 0;
        // @brief bind SSBO or UBO
        virtual void BindParameter(graphics::ParameterHandle parameter_id) = 0;
        // @brief write to SSBO or UBO
        template <typename T>
        void WriteParameter(graphics::ParameterHandle parameter_id, std::span<const T> data) { WriteParameter(parameter_id, std::as_bytes(data)); }
        // @brief write to SSBO or UBO
        virtual void WriteParameter(graphics::ParameterHandle parameter_id, std::span<const std::byte> data) = 0;
        // @brief destroy SSBO or UBO
        virtual void DestroyParameter(graphics::ParameterHandle parameter_id) = 0;

        FORR_NODISCARD virtual std::expected<graphics::PipelineHandle, graphics::PipelineCreationErrors>
                     CreatePipeline(const graphics::PipelineDesc& pipeline_desc) = 0;
        virtual void BindPipeline(graphics::PipelineHandle pipeline_id)          = 0;
        virtual void DestroyPipeline(graphics::PipelineHandle pipeline_id)       = 0;

        FORR_NODISCARD virtual uint32_t GetOrCreateTextureMetadataID(fe::pointer<resource::Texture> texture_handle) = 0;
        FORR_NODISCARD virtual uint32_t GetOrCreateSamplerID(fe::SamplerState sampler_state)                        = 0;

        virtual void BindTextures(std::span<const fe::TextureBindingRequest> texture_binding_requests,
                                  graphics::ParameterHandle                  texture_metadata_parameter_handle) = 0;

        virtual void BeginFrame()                                                               = 0;
        virtual void HandleRenderCommands(const render_graph::CommandList& render_command_list) = 0;
        virtual void EndFrame()                                                                 = 0;

        // TODO : remove this. It should work other way
        virtual void InitializeGPUResources() = 0;

        virtual GraphicsBackend GetCurrentGraphicsBackend() = 0;
    };
} // namespace fe
