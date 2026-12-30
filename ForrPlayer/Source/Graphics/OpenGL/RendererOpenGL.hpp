/*===============================================

    Forr Engine

    File : RendererOpenGL.hpp
    Role : OpenGL Renderer implementation

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <array>

#include "Forr/Graphics/IRenderer.hpp"
#include "OpenGLTypes.hpp"
#include <GLFW/glfw3.h>
#include "Tools.hpp"
#include "Graphics/Slang/SlangParser.hpp"

namespace fe {
    class RendererOpenGL : public IRenderer {
    private:
        struct FrameData {
            // Vulkan fence's analogue in OpenGL
            fe::gl::Sync                       sync{};
            std::vector<fe::gl::Buffer>        buffers_to_destroy{};
            std::vector<fe::gl::ShaderProgram> shader_programs_to_destory{};

            FrameData() = default;
        };

    public:
        RendererOpenGL(const RendererDesc& desc,
                       IPlatformSystem&    platform_system,
                       WindowHandle        primary_window_handle,
                       ResourceManager&    resource_manager);
        ~RendererOpenGL() override;

        RenderGraphBindings CreateRenderGraphResources(const RenderGraphCompileResult& compile_result) override;

        std::expected<graphics::ParameterHandle, graphics::ParameterCreationErrors>
             CreateParameter(const graphics::ParameterDesc& parameter_desc) override;
        void BindParameter(graphics::ParameterHandle parameter_id) override;
        void WriteParameter(graphics::ParameterHandle parameter_id, std::span<const std::byte> data) override;
        void DestroyParameter(graphics::ParameterHandle parameter_id) override;

        FORR_NODISCARD std::expected<graphics::PipelineHandle, graphics::PipelineCreationErrors>
                       CreatePipeline(const graphics::PipelineDesc& pipeline_desc) override;
        void           BindPipeline(graphics::PipelineHandle pipeline_id) override;
        void           DestroyPipeline(graphics::PipelineHandle pipeline_id) override;

        void BeginFrame() override;
        void EndFrame(const render_graph::CommandList& render_command_list) override;

        FORR_NODISCARD std::expected<fe::TextureMetadata, TextureMetadataCreatingError> GetOrCreateTextureMetadata(fe::pointer<resource::Texture> texture_handle) const override;

        void InitializeGPUResources() override;

        GraphicsBackend GetCurrentGraphicsBackend() override { return GraphicsBackend::OpenGL; }

    private:
        void   bindPipeline(const OpenGLPipeline& pipeline);
        GLuint createShaderProgramRaw(const shader::ProgramSources& program_sources);

        graphics::TextureHandle createRenderGraphImage(const render_graph::ImageDesc& image_desc);
        graphics::BufferHandle  createRenderGraphBuffer(const render_graph::BufferDesc& buffer_desc);

        graphics::TextureHandle createTexture(const resource::Texture& texture);
        graphics::MeshHandle    createMesh(const resource::Model::Mesh& mesh);

        GLuint getOrCreateSampler(fe::SamplerState sampler_state);

    private:
        void handleCommand(const render_graph::ImageBarrier& command);
        void handleCommand(const render_graph::BufferBarrier& command);
        void handleCommand(const render_graph::BeginRenderPass& command);
        void handleCommand(const render_graph::EndRenderPass& command);
        void handleCommand(const render_graph::DrawIndexed& command);
        void handleCommand(const render_graph::BindPipeline& command);
        void handleCommand(const render_graph::DrawModel& command);
        void handleCommand(const render_graph::BindBuffer& command);
        void handleCommand(const render_graph::WriteBuffer& command);
        void handleCommand(const render_graph::EmptyDraw& command);
        void handleCommand(const render_graph::DrawVerticesInstanced& command);
        void handleCommand(const render_graph::BindMesh& command);

    private:
        ResourceManager& m_ResourceManager;

        IPlatformSystem&                m_PlatformSystem;
        std::reference_wrapper<IWindow> m_PrimaryWindow;

        GLFWwindow* m_GLFWwindow = nullptr;

        std::array<FrameData, MAX_CONCURRENT_FRAMES> m_FrameData{};
        uint32_t                                     m_CurrentFrame{};

        // render targets' hash --> framebuffer
        std::unordered_map<uint64_t, gl::Framebuffer> m_FramebuffersCache{};

        fe::typed_pointer_storage<OpenGLMesh, graphics::MeshHandle>                     m_Meshes{};
        fe::typed_pointer_storage<OpenGLBuffer, graphics::BufferHandle>                 m_Buffers{};
        fe::typed_pointer_storage<OpenGLShaderParameterRing, graphics::ParameterHandle> m_Parameters{};
        fe::typed_pointer_storage<OpenGLPipeline, graphics::PipelineHandle>             m_Pipelines{};

        struct TextureBucket {
            uint32_t width{};
            uint32_t height{};
            GLenum   format{};

            fe::gl::Texture texture{};
            int32_t         last_layer_index{};

            int32_t get_free_layer() noexcept {
                return last_layer_index++;
            }

            bool has_free_layer(int32_t max_array_texture_layers) const noexcept {
                return last_layer_index < max_array_texture_layers;
            }
        };

        // hash --> texture 2D array
        std::unordered_map<uint64_t, TextureBucket> m_TextureBuckets{};
        // texture resource handle --> texture metadata
        mutable std::unordered_map<fe::pointer<resource::Texture>, fe::TextureMetadata> m_TextureMetadataCache{};
        // sampler state ( flags, settings ) --> sampler
        std::unordered_map<fe::SamplerState, fe::gl::Sampler> m_Samplers{};
    };
} // namespace fe
