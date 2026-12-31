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
        struct BucketTexturesHasher {
            constexpr static uint64_t FULL_SIZE = 64;

            constexpr static uint64_t WIDTH_SIZE   = 5;
            constexpr static uint64_t WIDTH_OFFSET = FULL_SIZE - WIDTH_SIZE;

            constexpr static uint64_t HEIGHT_SIZE   = 5;
            constexpr static uint64_t HEIGHT_OFFSET = FULL_SIZE - WIDTH_SIZE - HEIGHT_SIZE;

            constexpr static uint64_t FORMAT_SIZE   = 3;
            constexpr static uint64_t FORMAT_OFFSET = FULL_SIZE - WIDTH_SIZE - HEIGHT_SIZE - FORMAT_SIZE;

            constexpr static uint64_t MIP_LEVELS_SIZE   = 4;
            constexpr static uint64_t MIP_LEVELS_OFFSET = FULL_SIZE - WIDTH_SIZE - HEIGHT_SIZE - FORMAT_SIZE - MIP_LEVELS_SIZE;

            constexpr static uint64_t PAGE_SIZE   = 4;
            constexpr static uint64_t MAX_PAGES   = 1ULL << PAGE_SIZE;
            constexpr static uint64_t PAGE_OFFSET = FULL_SIZE - WIDTH_SIZE - HEIGHT_SIZE - FORMAT_SIZE - MIP_LEVELS_SIZE - PAGE_SIZE;

            constexpr static uint64_t LAYER_BITS  = 11;
            constexpr static uint64_t LAYER_MASK  = (1ULL << LAYER_BITS) - 1;
            constexpr static uint64_t BUCKET_MASK = ~LAYER_MASK;

            // hash is a uint64_t, which is calculated like this :
            //
            // bits       5       5       3          4           4                     31                       11
            // name     width   height  format   mip levels     page               unsed bits               layer index
            //          |||||   |||||    |||       ||||         ||||    |------------------------------|    |||||||||||
            // hash --> 00000   00000    000       0000         0000    00000000000000000000000000000000    00000000000
            //
            // TODO : some of the unsed bits are going to be used by the atlas logic

            constexpr static glm::uvec2 get_aligned_size(uint32_t width, uint32_t height) noexcept {
                return glm::uvec2{ std::bit_ceil(width), std::bit_ceil(height) };
            }

            constexpr static uint64_t hash_texture_parameters(glm::uvec2 aligned_size, resource::Texture::InternalFormat internal_format, size_t mip_levels) noexcept {
                int width_pow2  = std::bit_width(aligned_size.x) - 1;
                int height_pow2 = std::bit_width(aligned_size.y) - 1;

                return (static_cast<uint64_t>(width_pow2) << WIDTH_OFFSET) |
                       (static_cast<uint64_t>(height_pow2) << HEIGHT_OFFSET) |
                       (static_cast<uint64_t>(internal_format) << FORMAT_OFFSET) |
                       (static_cast<uint64_t>(mip_levels) << MIP_LEVELS_OFFSET);
            };

            constexpr static uint64_t get_bucket_key(graphics::TextureHandle gpu_handle) noexcept {
                return gpu_handle & BUCKET_MASK;
            }

            constexpr static uint64_t get_texture_layer(graphics::TextureHandle gpu_handle) noexcept {
                return gpu_handle & LAYER_MASK;
            }
        };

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

        void StartShadowPassTemp() override;
        void EndShadowPassTemp() override;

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

        void BindTextures(std::span<const fe::TextureBindingRequest> texture_binding_requests,
                          graphics::ParameterHandle                  texture_metadata_parameter_handle) override;

        void BeginFrame() override;
        void HandleRenderCommands(const render_graph::CommandList& render_command_list) override;
        void EndFrame() override;

        FORR_NODISCARD uint32_t GetOrCreateTextureMetadataID(fe::pointer<resource::Texture> texture_handle) override;
        FORR_NODISCARD uint32_t GetOrCreateSamplerID(fe::SamplerState sampler_state) override;

        void InitializeGPUResources() override;

        GraphicsBackend GetCurrentGraphicsBackend() override { return GraphicsBackend::OpenGL; }

    private:
        void   bindPipeline(const OpenGLPipeline& pipeline);
        GLuint createShaderProgramRaw(const shader::ProgramSources& program_sources);

        graphics::TextureHandle createRenderGraphImage(const render_graph::ImageDesc& image_desc);
        graphics::BufferHandle  createRenderGraphBuffer(const render_graph::BufferDesc& buffer_desc);

        graphics::TextureHandle createTexture(const resource::Texture& texture);
        graphics::MeshHandle    createMesh(const resource::Model::Mesh& mesh);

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

        std::vector<fe::TextureMetadata> m_TexturesMetadata{};
        // texture resource handle --> texture metadata index in 'm_TexturesMetadata'
        std::unordered_map<uint64_t, uint32_t> m_TextureMetadataCache{};

        std::vector<gl::Sampler> m_Samplers{};
        // sampler state ( flags, settings ) --> sampler index in 'm_Samplers'
        std::unordered_map<fe::SamplerState, uint32_t> m_SamplerCache{};
    };
} // namespace fe
