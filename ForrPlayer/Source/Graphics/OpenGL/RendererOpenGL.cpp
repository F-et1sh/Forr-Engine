/*===============================================

    Forr Engine

    File : RendererOpenGL.cpp
    Role : OpenGL Renderer implementation

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "RendererOpenGL.hpp"

static GLuint shadow_texture = 0;
static GLuint shadow_fbo     = 0;

fe::RendererOpenGL::RendererOpenGL(const RendererDesc& desc,
                                   IPlatformSystem&    platform_system,
                                   WindowHandle        primary_window_handle,
                                   ResourceManager&    resource_manager)
    : m_ResourceManager(resource_manager),
      m_PlatformSystem(platform_system),
      m_PrimaryWindow(*m_PlatformSystem.getWindow(primary_window_handle)) {

    m_GLFWwindow = (GLFWwindow*) m_PrimaryWindow.get().getNativeHandle();

    glfwMakeContextCurrent(m_GLFWwindow);

    glfwSwapInterval(desc.primary_window_desc.vsync); // set vsync ( only after calling glfwMakeContextCurrent )

    // Load OpenGL functions, gladLoadGL returns the loaded version, 0 on error.
    int version = gladLoadGL(glfwGetProcAddress);
    if (version == 0) {
        fe::logging::error("Failed to initialize OpenGL context");
        return;
    }

    // temp
    glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);

    // temp
    glCreateTextures(GL_TEXTURE_2D, 1, &shadow_texture);
    glTextureStorage2D(shadow_texture, 1, GL_DEPTH_COMPONENT24, 256, 256);

    glTextureParameteri(shadow_texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(shadow_texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(shadow_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTextureParameteri(shadow_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float border_color[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTextureParameterfv(shadow_texture, GL_TEXTURE_BORDER_COLOR, border_color);

    glCreateFramebuffers(1, &shadow_fbo);
    glNamedFramebufferTexture(shadow_fbo, GL_DEPTH_ATTACHMENT, shadow_texture, 0);

    //glNamedFramebufferDrawBuffer(shadow_fbo, GL_NONE);
    //glNamedFramebufferReadBuffer(shadow_fbo, GL_NONE);

    if (glCheckNamedFramebufferStatus(shadow_fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        fe::logging::error("shadow error");
    }
}

fe::RendererOpenGL::~RendererOpenGL() {
    glFinish();
}

void fe::RendererOpenGL::StartShadowPassTemp() {
    glBindFramebuffer(GL_FRAMEBUFFER, shadow_fbo);
    glViewport(0, 0, 2048, 2048);
    glClear(GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);

    //glCullFace(GL_FRONT);
}

void fe::RendererOpenGL::EndShadowPassTemp() {
    //glCullFace(GL_BACK);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, 1920, 1080);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBindTextureUnit(15, shadow_texture);
}

fe::RenderGraphBindings fe::RendererOpenGL::CreateRenderGraphResources(const RenderGraphCompileResult& compile_result) {
    RenderGraphBindings bindings{};
    bindings.image_bindings.reserve(compile_result.image_descs.size());

    for (const render_graph::ImageDesc& image_desc : compile_result.image_descs) {
        bindings.image_bindings[image_desc.handle.hashed_name] = {}; //this->createRenderGraphImage(image_desc);
    }

    for (const render_graph::BufferDesc& buffer_desc : compile_result.buffer_descs) {
        bindings.buffer_bindings[buffer_desc.handle.hashed_name] = this->createRenderGraphBuffer(buffer_desc);
    }

    return bindings;
}

std::expected<fe::graphics::ParameterHandle, fe::graphics::ParameterCreationErrors> fe::RendererOpenGL::CreateParameter(const graphics::ParameterDesc& parameter_desc) {
    uint32_t buffer_size = 16 * 1024; // 16KB

    if (parameter_desc.array_size != 0) {
        buffer_size = parameter_desc.array_size * parameter_desc.size;
    }

    OpenGLShaderParameterRing descriptor_ring{};

    for (auto& descriptor : descriptor_ring) {
        if (parameter_desc.descriptor_type == shader::DescriptorType::GENERIC) {
            return std::unexpected{ graphics::ParameterCreationErrors::FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR };
        }
        else if (parameter_desc.descriptor_type != shader::DescriptorType::UNIFORM_BUFFER &&
                 parameter_desc.descriptor_type != shader::DescriptorType::STORAGE_BUFFER) {
            return std::unexpected{ graphics::ParameterCreationErrors::UNSUPPORTED_DESCRIPTOR_TYPE };
        }

        GLuint buffer_raw{};
        glCreateBuffers(1, &buffer_raw);

        GLbitfield flags = GL_MAP_WRITE_BIT |
                           GL_MAP_PERSISTENT_BIT |
                           GL_MAP_COHERENT_BIT;

        glNamedBufferStorage(buffer_raw, buffer_size, nullptr, flags);
        descriptor.mapped = static_cast<std::byte*>(glMapNamedBufferRange(buffer_raw, 0, buffer_size, flags));

        if (!descriptor.mapped) {
            glDeleteBuffers(1, &buffer_raw);
            return std::unexpected{ graphics::ParameterCreationErrors::MAPPED_MEMORY_WAS_NULLPTR };
        }

        descriptor.buffer.attach(buffer_raw);
        descriptor.size = buffer_size;
        descriptor.type = parameter_desc.descriptor_type;
    }

    return m_Parameters.create(parameter_desc, std::move(descriptor_ring));
}

void fe::RendererOpenGL::BindParameter(fe::graphics::ParameterHandle parameter_id) {
    OpenGLShaderParameterRing* descriptor_ring = m_Parameters.get(parameter_id);
    if (!descriptor_ring) {
        fe::logging::error("Failed to write parameter. Failed to get descriptor ring.\nParameterHandle :\nindex = %i\ngeneration = %i\nset = %i\nbinding = %i",
                           static_cast<uint32_t>(parameter_id.index()),
                           static_cast<uint32_t>(parameter_id.generation()),
                           static_cast<uint32_t>(parameter_id.metadata().set),
                           static_cast<uint32_t>(parameter_id.metadata().binding));
        return;
    }
    OpenGLShaderParameter& descriptor = descriptor_ring->operator[](m_CurrentFrame);

    if (descriptor.type == shader::DescriptorType::STORAGE_BUFFER) {
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, static_cast<GLuint>(parameter_id.metadata().binding), descriptor.buffer.get());
    }
    else if (descriptor.type == shader::DescriptorType::UNIFORM_BUFFER) {
        glBindBufferBase(GL_UNIFORM_BUFFER, static_cast<GLuint>(parameter_id.metadata().binding), descriptor.buffer.get());
    }
    else {
        fe::logging::error("OpenGL::BindBuffer() : Failed to bind buffer. Unsupported descriptor type %i", descriptor.type);
    }
}

void fe::RendererOpenGL::WriteParameter(fe::graphics::ParameterHandle parameter_id, std::span<const std::byte> data) {
    OpenGLShaderParameterRing* descriptor_ring = m_Parameters.get(parameter_id);
    if (!descriptor_ring) {
        fe::logging::error("Failed to write parameter. Failed to get descriptor ring.\nParameterHandle :\nindex = %i\ngeneration = %i\nset = %i\nbinding = %i",
                           static_cast<uint32_t>(parameter_id.index()),
                           static_cast<uint32_t>(parameter_id.generation()),
                           static_cast<uint32_t>(parameter_id.metadata().set),
                           static_cast<uint32_t>(parameter_id.metadata().binding));
        return;
    }
    OpenGLShaderParameter& descriptor = descriptor_ring->operator[](m_CurrentFrame);
    if (data.size() > descriptor.size) {
        fe::logging::error("Failed to write parameter. Passed data size was bigger than descriptor size."
                           "\nPassed data size : %llu. Descriptor size : %llu"
                           "\nParameterHandle :\nindex = %i\ngeneration = %i\nset = %i\nbinding = %i",
                           static_cast<uint64_t>(data.size()),
                           static_cast<uint64_t>(descriptor.size),
                           static_cast<uint32_t>(parameter_id.index()),
                           static_cast<uint32_t>(parameter_id.generation()),
                           static_cast<uint32_t>(parameter_id.metadata().set),
                           static_cast<uint32_t>(parameter_id.metadata().binding));
        return;
    }
    std::memcpy(descriptor.mapped, data.data(), data.size());
}

void fe::RendererOpenGL::DestroyParameter(fe::graphics::ParameterHandle parameter_id) {
    OpenGLShaderParameterRing* descriptor_ring = m_Parameters.get(parameter_id);
    if (!descriptor_ring) {
        fe::logging::error("Failed to destroy parameter. Failed to get descriptor ring.\nParameterHandle :\nindex = %i\ngeneration = %i\nset = %i\nbinding = %i",
                           static_cast<uint32_t>(parameter_id.index()),
                           static_cast<uint32_t>(parameter_id.generation()),
                           static_cast<uint32_t>(parameter_id.metadata().set),
                           static_cast<uint32_t>(parameter_id.metadata().binding));
        return;
    }

    auto& buffers_to_destory = m_FrameData[m_CurrentFrame].buffers_to_destroy;
    buffers_to_destory.reserve(buffers_to_destory.size() + MAX_CONCURRENT_FRAMES);

    for (auto& descriptor : *descriptor_ring) {
        buffers_to_destory.emplace_back(std::move(descriptor.buffer));
    }

    m_Parameters.destroy(parameter_id);
}

std::expected<fe::graphics::PipelineHandle, fe::graphics::PipelineCreationErrors> fe::RendererOpenGL::CreatePipeline(const graphics::PipelineDesc& pipeline_desc) {
    SlangParser slang_parser{};
    auto        shader_sources_result = slang_parser.BuildShaderSources(pipeline_desc, m_ResourceManager);

    if (!shader_sources_result.has_value()) {
        switch (shader_sources_result.error()) {
            // TODO : provide correct errors here
            case fe::SlangParser::ShaderBuildErrors::COMPOSITION_FAILED:
                return std::unexpected{ graphics::PipelineCreationErrors::ERROR };
                break;
            default:
                return std::unexpected{ graphics::PipelineCreationErrors::ERROR };
        }
    }

    OpenGLPipeline opengl_pipeline{};

    GLuint shader_program_raw = this->createShaderProgramRaw(shader_sources_result.value());
    opengl_pipeline.shader_program.attach(shader_program_raw);

    GLint count = 0;
    glGetProgramInterfaceiv(shader_program_raw, GL_SHADER_STORAGE_BLOCK, GL_ACTIVE_RESOURCES, &count);
    for (GLint i = 0; i < count; i++) {
        char name[128]{};
        glGetProgramResourceName(shader_program_raw, GL_SHADER_STORAGE_BLOCK, i, sizeof(name), nullptr, name);
        GLenum prop    = GL_BUFFER_BINDING;
        GLint  binding = -1;
        glGetProgramResourceiv(shader_program_raw, GL_SHADER_STORAGE_BLOCK, i, 1, &prop, 1, nullptr, &binding);
        fe::logging::info("SSBO '%s' -> OpenGL binding = %d", name, binding);
    }

    // clang-format off
    switch (pipeline_desc.pipeline_flags.render_mode) {
        case RenderMode::POINTS        : opengl_pipeline.render_mode = GL_POINTS        ; break;
        case RenderMode::LINES         : opengl_pipeline.render_mode = GL_LINES         ; break;
        case RenderMode::LINE_LOOP     : opengl_pipeline.render_mode = GL_LINE_LOOP     ; break;
        case RenderMode::LINE_STRIP    : opengl_pipeline.render_mode = GL_LINE_STRIP    ; break;
        case RenderMode::TRIANGLES     : opengl_pipeline.render_mode = GL_TRIANGLES     ; break;
        case RenderMode::TRIANGLE_STRIP: opengl_pipeline.render_mode = GL_TRIANGLE_STRIP; break;
        case RenderMode::TRIANGLE_FAN  : opengl_pipeline.render_mode = GL_TRIANGLE_FAN  ; break;
        default:
            fe::logging::warning("Unified -> OpenGL. Unsupported render mode %i. Using GL_TRIANGLES as default",
                pipeline_desc.pipeline_flags.render_mode);
            opengl_pipeline.render_mode = GL_TRIANGLES;
    }
    // clang-format on

    opengl_pipeline.depth_test_enable = pipeline_desc.pipeline_flags.depth_test_enable;
    // clang-format off
    switch (pipeline_desc.pipeline_flags.depth_mode) {
        case DepthMode::NEVER   : opengl_pipeline.depth_mode = GL_NEVER   ; break;
        case DepthMode::LESS    : opengl_pipeline.depth_mode = GL_LESS    ; break;
        case DepthMode::EQUAL   : opengl_pipeline.depth_mode = GL_EQUAL   ; break;
        case DepthMode::LEQUAL  : opengl_pipeline.depth_mode = GL_LEQUAL  ; break;
        case DepthMode::GREATER : opengl_pipeline.depth_mode = GL_GREATER ; break;
        case DepthMode::NOTEQUAL: opengl_pipeline.depth_mode = GL_NOTEQUAL; break;
        case DepthMode::GEQUAL  : opengl_pipeline.depth_mode = GL_GEQUAL  ; break;
        case DepthMode::ALWAYS  : opengl_pipeline.depth_mode = GL_ALWAYS  ; break;
            default:
                fe::logging::warning("Unified -> OpenGL. Unsupported depth mode %i. Using GL_LESS as default",
                    pipeline_desc.pipeline_flags.depth_mode);
            opengl_pipeline.depth_mode = GL_LESS;
    }
    // clang-format on

    opengl_pipeline.cull_enable = pipeline_desc.pipeline_flags.cull_enable;
    // clang-format off
    switch (pipeline_desc.pipeline_flags.cull_mode) {
        case CullMode::NONE          : opengl_pipeline.cull_mode = GL_NONE          ; break;
        case CullMode::FRONT         : opengl_pipeline.cull_mode = GL_FRONT         ; break;
        case CullMode::BACK          : opengl_pipeline.cull_mode = GL_BACK          ; break;
        case CullMode::FRONT_AND_BACK: opengl_pipeline.cull_mode = GL_FRONT_AND_BACK; break;
            default:
                fe::logging::warning("Unified -> OpenGL. Unsupported cull mode %i. Using GL_BACK as default",
                    pipeline_desc.pipeline_flags.cull_mode);
            opengl_pipeline.cull_mode = GL_BACK;
    }
    // clang-format on

    return m_Pipelines.create(std::move(opengl_pipeline));
}

void fe::RendererOpenGL::BindPipeline(graphics::PipelineHandle pipeline_id) {
    OpenGLPipeline* pipeline = m_Pipelines.get(pipeline_id);
    if (!pipeline) {
        fe::logging::error("Failed to bind pipeline. Failed to get pipeline.\nPipelineHandle :\nindex = %i\ngeneration = %i",
                           static_cast<uint32_t>(pipeline_id.index()),
                           static_cast<uint32_t>(pipeline_id.generation()));
        return;
    }

    glUseProgram(pipeline->shader_program.get());

    if (pipeline->depth_test_enable) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(pipeline->depth_mode);
    }
    else {
        glDisable(GL_DEPTH_TEST);
    }

    glFrontFace(GL_CCW);

    if (pipeline->cull_enable) {
        glEnable(GL_CULL_FACE);
        glCullFace(pipeline->cull_mode);
    }
    else {
        glDisable(GL_CULL_FACE);
    }
}

void fe::RendererOpenGL::DestroyPipeline(graphics::PipelineHandle pipeline_id) {
    OpenGLPipeline* pipeline = m_Pipelines.get(pipeline_id);
    if (!pipeline) {
        fe::logging::error("Failed to destroy pipeline. Failed to get pipeline.\nPipelineHandle :\nindex = %i\ngeneration = %i",
                           static_cast<uint32_t>(pipeline_id.index()),
                           static_cast<uint32_t>(pipeline_id.generation()));
        return;
    }

    m_FrameData[m_CurrentFrame].shader_programs_to_destory.emplace_back(std::move(pipeline->shader_program));

    m_Pipelines.destroy(pipeline_id);
}

void fe::RendererOpenGL::BindTextures(std::span<const fe::TextureBindingRequest> texture_binding_requests,
                                      graphics::ParameterHandle                  texture_metadata_parameter_handle) {
    if (texture_binding_requests.empty() || !texture_metadata_parameter_handle.is_valid()) {
        return;
    }

    constexpr static uint64_t MAX_UNITS_COUNT = 16;

    struct UnitSlot {
        uint64_t bucket_hash = std::numeric_limits<uint64_t>::max();
        uint32_t sampler_id  = std::numeric_limits<uint32_t>::max();
    };

    std::array<UnitSlot, MAX_UNITS_COUNT> units{};
    uint32_t                              active_units = 0;

    for (const auto& binding_request : texture_binding_requests) {
        uint64_t bucket_hash = BucketTexturesHasher::get_bucket_key(binding_request.gpu_handle);

        uint32_t assigned_unit = std::numeric_limits<uint32_t>::max();
        for (uint32_t i = 0; i < active_units; i++) {
            if (units[i].bucket_hash == bucket_hash &&
                units[i].sampler_id == binding_request.sampler_id) {
                assigned_unit = i;
                break;
            }
        }

        if (assigned_unit == std::numeric_limits<uint32_t>::max()) {
            if (active_units >= MAX_UNITS_COUNT) {
                fe::logging::error("Failed to bind textures in 'fe::RendererOpenGL::BindTextures()'. Too much active textures %i. Current limit is %llu",
                                   active_units,
                                   MAX_UNITS_COUNT);
                break;
            }
            assigned_unit        = active_units++;
            units[assigned_unit] = { bucket_hash, binding_request.sampler_id };

            auto it = m_TextureBuckets.find(bucket_hash);

            GLuint opengl_texture = it->second.texture;
            GLuint opengl_sampler = m_Samplers[binding_request.sampler_id];

            glBindTextureUnit(assigned_unit, opengl_texture);
            glBindSampler(assigned_unit, opengl_sampler);
        }

        m_TexturesMetadata[binding_request.metadata_index].bucket_unit = assigned_unit;
    }

    this->BindParameter(texture_metadata_parameter_handle);
    this->WriteParameter(texture_metadata_parameter_handle, std::as_bytes(std::span{ m_TexturesMetadata.data(), m_TexturesMetadata.size() }));
}

void fe::RendererOpenGL::BeginFrame() {
    if (m_FrameData[m_CurrentFrame].sync) {
        glClientWaitSync(m_FrameData[m_CurrentFrame].sync, GL_SYNC_FLUSH_COMMANDS_BIT, GL_TIMEOUT_IGNORED);
    }

    m_FrameData[m_CurrentFrame].buffers_to_destroy.clear();
    m_FrameData[m_CurrentFrame].shader_programs_to_destory.clear();
}

void fe::RendererOpenGL::HandleRenderCommands(const render_graph::CommandList& render_command_list) {
    render_command_list.handle_all([&](const auto& command) { this->handleCommand(command); });
}

void fe::RendererOpenGL::EndFrame() {
    glfwSwapBuffers(m_GLFWwindow);

    m_FrameData[m_CurrentFrame].sync.reset();

    GLsync sync_raw = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    m_FrameData[m_CurrentFrame].sync.attach(sync_raw);

    m_CurrentFrame = (m_CurrentFrame + 1) % MAX_CONCURRENT_FRAMES;
}

uint32_t fe::RendererOpenGL::GetOrCreateTextureMetadataID(fe::pointer<resource::Texture> texture_handle) {
    auto cache_it = m_TextureMetadataCache.find(texture_handle.packed());
    if (cache_it != m_TextureMetadataCache.end()) {
        return cache_it->second;
    }

    if (!texture_handle.is_valid()) {
        return 0; // TODO : provide fallbacks
    }

    auto* texture = m_ResourceManager.GetResource(texture_handle);
    if (!texture) {
        return 0; // TODO : provide fallbacks
    }

    uint64_t bucket_key = BucketTexturesHasher::get_bucket_key(texture->gpu_handle);

    auto it = m_TextureBuckets.find(bucket_key);
    if (it == m_TextureBuckets.end()) {
        return 0; // TODO : provide fallbacks
    }

    uint32_t       layer = static_cast<uint32_t>(BucketTexturesHasher::get_texture_layer(texture->gpu_handle));
    const uint32_t id    = static_cast<uint32_t>(m_TexturesMetadata.size());
    m_TexturesMetadata.push_back(fe::TextureMetadata{ .bucket_unit = {}, // this will be set in 'fe::RendererOpenGL::BindTextures()'
                                                      .layer_index = layer,
                                                      .uv_scale    = float2(texture->width, texture->height) / float2(it->second.width, it->second.height) });
    m_TextureMetadataCache.emplace(texture_handle.packed(), id);

    return id;
}

uint32_t fe::RendererOpenGL::GetOrCreateSamplerID(fe::SamplerState sampler_state) {
    auto it = m_SamplerCache.find(sampler_state);
    if (it != m_SamplerCache.end()) {
        return it->second;
    }

    gl::Sampler opengl_sampler{};

    GLuint opengl_sampler_id_raw{};
    glCreateSamplers(1, &opengl_sampler_id_raw);

    auto get_mag_filter = [](fe::SamplerState::Filter filter) -> GLint {
        switch (filter) {
            case fe::SamplerState::Filter::NEAREST:
                return GL_NEAREST;
            case fe::SamplerState::Filter::LINEAR:
                return GL_LINEAR;
            case fe::SamplerState::Filter::NONE:
                fe::logging::warning("Unified -> OpenGL. Got 'fe::SamplerState::Filter::NONE' as mag filter of texture. Setting 'GL_LINEAR' as default");
                return GL_LINEAR;
            default:
                fe::logging::warning("Unified -> OpenGL. Unsupported filter %i. Setting 'GL_LINEAR' as default",
                                     static_cast<int>(filter));
                return GL_LINEAR;
        }
    };
    auto get_min_filter = [](fe::SamplerState::Filter filter, fe::SamplerState::Filter mip_filter) -> GLint {
        if (mip_filter == fe::SamplerState::Filter::NONE) {
            return (filter == fe::SamplerState::Filter::NEAREST) ? GL_NEAREST : GL_LINEAR;
        }

        if (filter == fe::SamplerState::Filter::NEAREST) {
            return (mip_filter == fe::SamplerState::Filter::NEAREST)
                       ? GL_NEAREST_MIPMAP_NEAREST
                       : GL_NEAREST_MIPMAP_LINEAR;
        }

        return (mip_filter == fe::SamplerState::Filter::NEAREST)
                   ? GL_LINEAR_MIPMAP_NEAREST
                   : GL_LINEAR_MIPMAP_LINEAR;
    };
    auto get_wrap = [](fe::SamplerState::Wrap wrap) -> GLint {
        switch (wrap) {
            case fe::SamplerState::Wrap::CLAMP_TO_EDGE:
                return GL_CLAMP_TO_EDGE;
            case fe::SamplerState::Wrap::MIRRORED_REPEAT:
                return GL_MIRRORED_REPEAT;
            case fe::SamplerState::Wrap::REPEAT:
                return GL_REPEAT;
            default:
                fe::logging::warning("Unified -> OpenGL. Unsupported wrap %i. Setting 'GL_REPEAT' as default",
                                     static_cast<int>(wrap));
                return GL_REPEAT;
        }
        return GL_REPEAT;
    };

    glSamplerParameteri(opengl_sampler_id_raw, GL_TEXTURE_WRAP_S, get_wrap(sampler_state.wrap_s));
    glSamplerParameteri(opengl_sampler_id_raw, GL_TEXTURE_WRAP_T, get_wrap(sampler_state.wrap_t));
    glSamplerParameteri(opengl_sampler_id_raw, GL_TEXTURE_MAG_FILTER, get_mag_filter(sampler_state.filter));
    glSamplerParameteri(opengl_sampler_id_raw, GL_TEXTURE_MIN_FILTER, get_min_filter(sampler_state.filter, sampler_state.mip_map_filter));
    glSamplerParameterf(opengl_sampler_id_raw, GL_TEXTURE_MAX_ANISOTROPY_EXT, 16.0f); // TODO : do something with this

    opengl_sampler.attach(opengl_sampler_id_raw);

    const uint32_t id = static_cast<uint32_t>(m_Samplers.size());
    m_Samplers.push_back(std::move(opengl_sampler));
    m_SamplerCache.emplace(sampler_state, id);

    return id;
}

void fe::RendererOpenGL::InitializeGPUResources() {
    m_ResourceManager.RunForEach<resource::Texture>([&](resource::Texture& texture) {
        texture.gpu_handle = this->createTexture(texture);

        fe::logging::info("Loaded texture's size : %i %i", texture.width, texture.height);
    });

    m_ResourceManager.RunForEach<resource::Model>([&](resource::Model& model) {
        for (auto& mesh : model.meshes) {
            mesh.gpu_handle = this->createMesh(mesh);
        }

        fe::logging::info("Loaded model's mesh count %i", model.meshes.size());
    });
}

void fe::RendererOpenGL::bindPipeline(const OpenGLPipeline& pipeline) {
    glUseProgram(pipeline.shader_program.get());

    //m_CurrentRenderMode = pipeline.render_mode;

    if (pipeline.depth_test_enable) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(pipeline.depth_mode);
    }
    else {
        glDisable(GL_DEPTH_TEST);
    }

    //// TODO : enable this
    ////
    ////if (pipeline.cull_enable) {
    //glEnable(GL_CULL_FACE);
    //glCullFace(GL_BACK);
    //glFrontFace(GL_CCW);
    ////}
    ////else {
    ////glDisable(GL_CULL_FACE);
    ////}
}

GLuint fe::RendererOpenGL::createShaderProgramRaw(const shader::ProgramSources& program_sources) {
    GLuint opengl_shader_program_raw = glCreateProgram();
    bool   compilation_failed{};

    for (const auto& [shader_type, source_code] : program_sources) {
        unsigned int opengl_type{};
        unsigned int opengl_shader{};

        // clang-format off
        switch (shader_type) {
            case shader::StageBits::VERTEX  : opengl_type = GL_VERTEX_SHADER  ; break;
            case shader::StageBits::FRAGMENT: opengl_type = GL_FRAGMENT_SHADER; break;
            case shader::StageBits::GEOMETRY: opengl_type = GL_GEOMETRY_SHADER; break;
            case shader::StageBits::COMPUTE : opengl_type = GL_COMPUTE_SHADER ; break;
                
            case shader::StageBits::NONE:
                fe::logging::error("Failed to create an OpenGL shader program. StageBits was NONE");
                return 0;
                    break;
        }
        // clang-format on

        opengl_shader = glCreateShader(opengl_type);

        // code for SPIR-V importing

        //glShaderBinary(1, &opengl_shader, GL_SHADER_BINARY_FORMAT_SPIR_V, source_code.data(), source_code.size());
        //glSpecializeShader(opengl_shader, "main", 0, nullptr, nullptr);

        // code for GLSL importing

        const char* glsl_text_ptr = reinterpret_cast<const char*>(source_code.data());
        GLint       length        = static_cast<GLint>(source_code.size());
        glShaderSource(opengl_shader, 1, &glsl_text_ptr, &length);

        glCompileShader(opengl_shader);

        int result = 0;
        glGetShaderiv(opengl_shader, GL_COMPILE_STATUS, &result);
        if (result == GL_FALSE) {
            int length = 0;
            glGetShaderiv(opengl_shader, GL_INFO_LOG_LENGTH, &length);
            char* message = (char*) _malloca(length * sizeof(char));
            glGetShaderInfoLog(opengl_shader, length, &length, message);

            fe::logging::error("Unified -> OpenGL. Failed to compile a shader\nMessage : %s", message);
            compilation_failed = true;
        }
        else {
            glAttachShader(opengl_shader_program_raw, opengl_shader);
        }

        glDeleteShader(opengl_shader);
    };

    if (compilation_failed) {
        glDeleteProgram(opengl_shader_program_raw);
        return 0;
    }

    glLinkProgram(opengl_shader_program_raw);
    glValidateProgram(opengl_shader_program_raw);

    return opengl_shader_program_raw;
}

fe::graphics::TextureHandle fe::RendererOpenGL::createRenderGraphImage(const render_graph::ImageDesc& image_desc) {
    //GLuint opengl_texture_raw{};
    //GLenum target{};

    //switch (image_desc.type) {
    //    case render_graph::ImageType::IMAGE_TYPE_1D:
    //        target = GL_TEXTURE_1D;
    //        break;
    //    case render_graph::ImageType::IMAGE_TYPE_2D:
    //        target = GL_TEXTURE_2D;
    //        break;
    //    case render_graph::ImageType::IMAGE_TYPE_3D:
    //        target = GL_TEXTURE_3D;
    //        break;
    //    default:
    //        fe::logging::error("Unified RenderGraph -> OpenGL. Unsupported image type %i. Using GL_TEXTURE_2D as default", image_desc.type);
    //        target = GL_TEXTURE_2D;
    //}

    //glCreateTextures(target, 1, &opengl_texture_raw);
    //glBindTexture(target, opengl_texture_raw);

    //GLenum internal_format = GL_RGBA8;
    //GLenum data_format     = GL_RGBA;
    //GLenum data_type       = GL_UNSIGNED_BYTE;

    //// clang-format off
    //switch (image_desc.format) {
    //    case render_graph::Format::RGBA8_UNORM       : internal_format = GL_RGBA8                ; data_format = GL_RGBA             ; data_type = GL_UNSIGNED_BYTE                  ; break;
    //    case render_graph::Format::RGBA8_SRGB        : internal_format = GL_SRGB8_ALPHA8         ; data_format = GL_RGBA             ; data_type = GL_UNSIGNED_BYTE                  ; break;
    //    case render_graph::Format::BGRA8_UNORM       : internal_format = GL_RGBA8                ; data_format = GL_BGRA             ; data_type = GL_UNSIGNED_BYTE                  ; break;
    //    case render_graph::Format::RGBA16_SFLOAT     : internal_format = GL_RGBA16F              ; data_format = GL_RGBA             ; data_type = GL_FLOAT                          ; break;
    //    case render_graph::Format::R11G11B10_SFLOAT  : internal_format = GL_R11F_G11F_B10F       ; data_format = GL_RGB              ; data_type = GL_FLOAT                          ; break;
    //    case render_graph::Format::RG16_SFLOAT       : internal_format = GL_RG16F                ; data_format = GL_RG               ; data_type = GL_FLOAT                          ; break;
    //    case render_graph::Format::R32_UINT          : internal_format = GL_R32UI                ; data_format = GL_RED_INTEGER      ; data_type = GL_UNSIGNED_INT                   ; break;
    //    case render_graph::Format::R32_SFLOAT        : internal_format = GL_R32F                 ; data_format = GL_RED              ; data_type = GL_FLOAT                          ; break;
    //    case render_graph::Format::D32_SFLOAT        : internal_format = GL_DEPTH_COMPONENT32F   ; data_format = GL_DEPTH_COMPONENT  ; data_type = GL_FLOAT                          ; break;
    //    case render_graph::Format::D24_UNORM_S8_UINT : internal_format = GL_DEPTH24_STENCIL8     ; data_format = GL_DEPTH_STENCIL    ; data_type = GL_UNSIGNED_INT_24_8              ; break;
    //    case render_graph::Format::D32_SFLOAT_S8_UINT: internal_format = GL_DEPTH32F_STENCIL8    ; data_format = GL_DEPTH_STENCIL    ; data_type = GL_FLOAT_32_UNSIGNED_INT_24_8_REV ; break;
    //
    //    default:
    //        fe::logging::warning("Unified RenderGraph -> OpenGL. Unsupported format %i. Using GL_RGBA8 as default", image_desc.format);
    //}
    //// clang-format on

    //// clang-format off
    //switch (image_desc.type) {
    //    case render_graph::ImageType::IMAGE_TYPE_1D: glTexImage1D(GL_TEXTURE_1D, 0, internal_format, image_desc.extent.x                                          , 0, data_format, data_type, nullptr); break;
    //    case render_graph::ImageType::IMAGE_TYPE_2D: glTexImage2D(GL_TEXTURE_2D, 0, internal_format, image_desc.extent.x, image_desc.extent.y                     , 0, data_format, data_type, nullptr); break;
    //    case render_graph::ImageType::IMAGE_TYPE_3D: glTexImage3D(GL_TEXTURE_3D, 0, internal_format, image_desc.extent.x, image_desc.extent.y, image_desc.extent.z, 0, data_format, data_type, nullptr); break;
    //        default:
    //        // already mentioned upper
    //        glTexImage2D(GL_TEXTURE_2D, 0, internal_format, image_desc.extent.x, image_desc.extent.y, 0, data_format, data_type, nullptr);
    //}
    //// clang-format on

    //glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    //glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    //glBindTexture(target, 0);

    //OpenGLTexture opengl_texture{};
    //opengl_texture.texture.attach(opengl_texture_raw);

    //return m_Textures.create(std::move(opengl_texture));

    return {};
}

fe::graphics::BufferHandle fe::RendererOpenGL::createRenderGraphBuffer(const render_graph::BufferDesc& buffer_desc) {
    GLuint buffer_raw{};
    glCreateBuffers(1, &buffer_raw);

    // TODO : provide using 'buffer_desc.usage'
    GLbitfield flags = 0;

    glNamedBufferStorage(buffer_raw, buffer_desc.size_in_bytes, nullptr, flags);

    OpenGLBuffer opengl_buffer{};
    opengl_buffer.buffer.attach(buffer_raw);
    opengl_buffer.size = buffer_desc.size_in_bytes;

    return m_Buffers.create(std::move(opengl_buffer));
}

fe::graphics::TextureHandle fe::RendererOpenGL::createTexture(const resource::Texture& texture) {
    GLint max_array_texture_layers{ 256 };
    //glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &max_array_texture_layers);

    auto aligned_size = BucketTexturesHasher::get_aligned_size(texture.width, texture.height);

    GLenum internal_format{};
    GLenum data_format{};

    // clang-format off
    switch (texture.internal_format) {
        case resource::Texture::InternalFormat::RGBA8       : internal_format = GL_RGBA8       ; break;
        case resource::Texture::InternalFormat::RGB8        : internal_format = GL_RGB8        ; break;
        case resource::Texture::InternalFormat::RG8         : internal_format = GL_RG8         ; break;
        case resource::Texture::InternalFormat::SRGB8_ALPHA8: internal_format = GL_SRGB8_ALPHA8; break;
        case resource::Texture::InternalFormat::SRGB8       : internal_format = GL_SRGB8       ; break;
        default:
            fe::logging::error("Unified -> OpenGL. Unsupported internal format %i. Using GL_RGBA8 as default", texture.internal_format);
            internal_format = GL_RGBA8;
    }
    // clang-format on

    // clang-format off
    switch (texture.data_format) {
        case resource::Texture::DataFormat::RGBA: data_format = GL_RGBA; break;
        case resource::Texture::DataFormat::RGB : data_format = GL_RGB ; break;
        case resource::Texture::DataFormat::RG  : data_format = GL_RG  ; break;
        case resource::Texture::DataFormat::RED : data_format = GL_RED ; break;
        default:
            fe::logging::error("Unified -> OpenGL. Unsupported data format %i. Using GL_RGBA as default", texture.internal_format);
            internal_format = GL_RGBA;
    }
    // clang-format on

    auto create_texture_bucket = [&](uint64_t bucket_hash) -> auto {
        GLuint texture_array_id_raw{};
        glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &texture_array_id_raw);

        GLsizei levels = std::max<GLsizei>(1, static_cast<GLsizei>(texture.mip_levels.size()));
        glTextureStorage3D(texture_array_id_raw, levels, internal_format, aligned_size.x, aligned_size.y, max_array_texture_layers);

        auto [inserted_it, _] = m_TextureBuckets.emplace(bucket_hash,
                                                         TextureBucket{
                                                             .width            = aligned_size.x,
                                                             .height           = aligned_size.y,
                                                             .format           = internal_format,
                                                             .texture          = fe::gl::Texture{ texture_array_id_raw },
                                                             .last_layer_index = 0,
                                                         });
        return inserted_it;
    };

    uint64_t base_hash   = BucketTexturesHasher::hash_texture_parameters(aligned_size, texture.internal_format, texture.mip_levels.size());
    uint64_t bucket_hash = base_hash;

    std::decay_t<decltype(m_TextureBuckets)>::iterator it{};
    for (uint64_t page = 0; page < BucketTexturesHasher::MAX_PAGES; page++) {
        bucket_hash = base_hash | (page << BucketTexturesHasher::PAGE_OFFSET);
        it          = m_TextureBuckets.find(bucket_hash);

        if (it == m_TextureBuckets.end()) {
            it = create_texture_bucket(bucket_hash);
            break;
        }

        if (it->second.has_free_layer(max_array_texture_layers)) {
            break;
        }

        if (page == BucketTexturesHasher::MAX_PAGES - 1) {
            fe::logging::warning("Unified -> OpenGL. Out of bucket pages for texture with parameters :"
                                 "\nAligned width : %i"
                                 "\nAligned height : %i"
                                 "\nData format : %i",
                                 aligned_size.x,
                                 aligned_size.y,
                                 static_cast<int>(texture.data_format));
            return 0; // TODO : provide fallbacks
        }
    }

    int32_t layer = it->second.get_free_layer();

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTextureSubImage3D(it->second.texture, 0, 0, 0, layer, texture.width, texture.height, 1, data_format, GL_UNSIGNED_BYTE, texture.bytes.get());

    return bucket_hash | static_cast<uint64_t>(layer);
}

GLuint instance_id_vbo{};

// rewrite this
fe::graphics::MeshHandle fe::RendererOpenGL::createMesh(const resource::Model::Mesh& mesh) {
    if (!instance_id_vbo) {
        constexpr uint32_t    MAX_INSTANCES = 65536;
        std::vector<uint32_t> instance_indices(MAX_INSTANCES);
        std::iota(instance_indices.begin(), instance_indices.end(), 0u);

        glCreateBuffers(1, &instance_id_vbo);
        glNamedBufferStorage(instance_id_vbo,
                             instance_indices.size() * sizeof(uint32_t),
                             instance_indices.data(),
                             0);
    }

    GLuint vao{};
    GLuint vbo{};
    GLuint ebo{};

    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &vbo);
    glCreateBuffers(1, &ebo);

    glNamedBufferStorage(vbo, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), 0);
    glNamedBufferStorage(ebo, mesh.indices.size() * sizeof(GLuint), mesh.indices.data(), 0);

    constexpr GLuint VERTEX_BINDING_INDEX   = 0;
    constexpr GLuint INSTANCE_BINDING_INDEX = 1;

    glVertexArrayVertexBuffer(vao, VERTEX_BINDING_INDEX, vbo, 0, sizeof(Vertex));
    glVertexArrayVertexBuffer(vao, INSTANCE_BINDING_INDEX, instance_id_vbo, 0, sizeof(uint32_t));
    glVertexArrayBindingDivisor(vao, INSTANCE_BINDING_INDEX, 1);
    glVertexArrayElementBuffer(vao, ebo);

    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    glVertexArrayAttribBinding(vao, 0, VERTEX_BINDING_INDEX);

    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribFormat(vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
    glVertexArrayAttribBinding(vao, 1, VERTEX_BINDING_INDEX);

    glEnableVertexArrayAttrib(vao, 2);
    glVertexArrayAttribFormat(vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, texture_coord));
    glVertexArrayAttribBinding(vao, 2, VERTEX_BINDING_INDEX);

    constexpr GLuint INSTANCE_ID_LOCATION = 4;
    glEnableVertexArrayAttrib(vao, INSTANCE_ID_LOCATION);
    glVertexArrayAttribIFormat(vao, INSTANCE_ID_LOCATION, 1, GL_UNSIGNED_INT, 0);
    glVertexArrayAttribBinding(vao, INSTANCE_ID_LOCATION, INSTANCE_BINDING_INDEX);

    OpenGLMesh opengl_mesh{};
    opengl_mesh.primitives.reserve(mesh.primitives.size());

    for (const auto& primitive : mesh.primitives) {
        auto& opengl_primitive        = opengl_mesh.primitives.emplace_back();
        opengl_primitive.index_count  = primitive.index_count;
        opengl_primitive.index_offset = primitive.index_offset;
    }

    opengl_mesh.vao.attach(vao);
    opengl_mesh.vbo.attach(vbo);
    opengl_mesh.ebo.attach(ebo);

    return m_Meshes.create(std::move(opengl_mesh));
}

void fe::RendererOpenGL::handleCommand(const render_graph::ImageBarrier& command) {
    //OpenGLTexture* opengl_texture = m_Textures.get(command.handle.storage_index);
    //
    //if (!opengl_texture) {
    //    fe::logging::error("Failed to process 'render_graph::BeginRenderPass' command. Couldn't find texture with handle %llu ( as packed )",
    //                       command.handle.storage_index.packed());
    //    return;
    //}
    //
    //uint64_t texture_handle = opengl_texture->texture;

    //if (command.new_state == ResourceState::SHADER_READ_ONLY) {
    //    //if (!glIsTextureHandleResidentARB(resident_id)) {
    //    //    glMakeTextureHandleResidentARB(resident_id);
    //    //}
    //
    //    if (command.old_state == ResourceState::UNORDERED_ACCESS) {
    //        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    //    }
    //}
    //else if (command.new_state == ResourceState::RENDER_TARGET ||
    //         command.new_state == ResourceState::DEPTH_READ) {
    //
    //    //if (glIsTextureHandleResidentARB(resident_id)) {
    //    //    glMakeTextureHandleNonResidentARB(resident_id);
    //    //}
    //}
    //else if (command.old_state == ResourceState::RENDER_TARGET &&
    //         command.new_state == ResourceState::UNORDERED_ACCESS) {
    //
    //    glMemoryBarrier(GL_FRAMEBUFFER_BARRIER_BIT);
    //}
}

void fe::RendererOpenGL::handleCommand(const render_graph::BufferBarrier& command) {
    // TODO : provide this
}

void fe::RendererOpenGL::handleCommand(const render_graph::BeginRenderPass& command) {
    //if (command.is_to_screen) {
    //    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    //
    //    glViewport(command.viewport.offset.x,
    //               command.viewport.offset.y,
    //               command.viewport.extent.x,
    //               command.viewport.extent.y);
    //
    //    GLbitfield clear_mask{};
    //    if (command.is_clears_color) {
    //        glClearColor(command.clear_color_value.r,
    //                     command.clear_color_value.g,
    //                     command.clear_color_value.b,
    //                     command.clear_color_value.a);
    //        clear_mask |= GL_COLOR_BUFFER_BIT;
    //    }
    //
    //    if (command.is_clears_depth) {
    //        glClearDepth(command.clear_depth_value);
    //        clear_mask |= GL_DEPTH_BUFFER_BIT;
    //    }
    //
    //    if (clear_mask != 0) glClear(clear_mask);
    //
    //    return;
    //}
    //
    //GLuint framebuffer_raw{};
    //
    //uint64_t framebuffer_hash = render_graph::color_depth_targets_hash(command.color_targets,
    //                                                                   command.color_targets_count,
    //                                                                   command.depth_target);
    //
    //auto it = m_FramebuffersCache.find(framebuffer_hash);
    //if (it != m_FramebuffersCache.end()) {
    //    framebuffer_raw = it->second.get();
    //}
    //else {
        //glCreateFramebuffers(1, &framebuffer_raw);
        //glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_raw);

        //for (size_t i = 0; i < command.color_targets_count; i++) {
        //    graphics::TextureHandle texture_index  = command.color_targets[i];
        //    OpenGLTexture*          opengl_texture = m_Textures.get(texture_index);

        //    if (!opengl_texture) {
        //        fe::logging::error("Failed to process 'render_graph::BeginRenderPass' command. Couldn't find color target ( texture ) with handle %llu ( as packed )",
        //                           texture_index.packed());
        //        return;
        //    }

        //    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, opengl_texture->texture, 0);
        //}

        //if (command.has_depth_target) {
        //    OpenGLTexture* opengl_texture = m_Textures.get(command.depth_target);

        //    if (!opengl_texture) {
        //        fe::logging::error("Failed to process 'render_graph::BeginRenderPass' command. Couldn't find depth target ( texture ) with handle %llu ( as packed )",
        //                           command.depth_target.packed());
        //        return;
        //    }

        //    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, opengl_texture->texture, 0);
        //}

        //std::vector<GLenum> attachments{};

        //for (size_t i = 0; i < command.color_targets_count; i++) {
        //    attachments.push_back(GL_COLOR_ATTACHMENT0 + i);
        //}

        //if (attachments.empty()) {
        //    glDrawBuffer(GL_NONE);
        //    glReadBuffer(GL_NONE);
        //}
        //else {
        //    glDrawBuffers(static_cast<GLsizei>(attachments.size()), attachments.data());
        //}

        //if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        //    fe::logging::error("Unified RenderGraph -> OpenGL. Framebuffer status is incomplete");
        //}

        //m_FramebuffersCache[framebuffer_hash] = std::move(gl::Framebuffer{ framebuffer_raw });
    //}
    //
    //glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_raw);
    //glViewport(0, 0, command.viewport.extent.x, command.viewport.extent.y);
    //
    //GLbitfield clear_mask{};
    //if (command.is_clears_color) {
    //    glClearColor(command.clear_color_value.r,
    //                 command.clear_color_value.g,
    //                 command.clear_color_value.b,
    //                 command.clear_color_value.a);
    //    clear_mask |= GL_COLOR_BUFFER_BIT;
    //}
    //
    //if (command.is_clears_depth) {
    //    glClearDepth(command.clear_depth_value);
    //    clear_mask |= GL_DEPTH_BUFFER_BIT;
    //}
    //
    //if (clear_mask != 0) glClear(clear_mask);
}

void fe::RendererOpenGL::handleCommand(const render_graph::EndRenderPass& end_render_pass) {
    glBindVertexArray(0);
    glUseProgram(0);
}

void fe::RendererOpenGL::handleCommand(const render_graph::DrawIndexed& command) {
    glDrawElementsInstancedBaseVertexBaseInstance(GL_TRIANGLES,
                                                  command.index_count,
                                                  GL_UNSIGNED_INT,
                                                  reinterpret_cast<void*>(command.first_index * sizeof(uint32_t)),
                                                  command.instance_count,
                                                  command.vertex_offset,
                                                  command.first_instance);
}

void fe::RendererOpenGL::handleCommand(const render_graph::BindPipeline& command) {
    this->BindPipeline(command.pipeline_id);
}

// TODO : remove
void fe::RendererOpenGL::handleCommand(const render_graph::DrawModel& command) {
    const resource::Model& model = *m_ResourceManager.GetResource(command.model_ptr);

    for (const auto& mesh : model.meshes) {
        auto* opengl_mesh = m_Meshes.get(mesh.gpu_handle);
        if (!opengl_mesh) assert(false);
        glBindVertexArray(opengl_mesh->vao);

        for (const auto& primitive : opengl_mesh->primitives) {
            glDrawElementsInstancedBaseVertexBaseInstance(GL_TRIANGLES,
                                                          primitive.index_count,
                                                          GL_UNSIGNED_INT,
                                                          (void*) primitive.index_offset,
                                                          1,
                                                          0,
                                                          command.first_instance);
        }
    }
}

void fe::RendererOpenGL::handleCommand(const render_graph::BindBuffer& command) {
    this->BindParameter(command.parameter_id);
}

void fe::RendererOpenGL::handleCommand(const render_graph::WriteBuffer& command) {
    this->WriteParameter(command.parameter_id, command.data);
}

GLuint blankVAO    = 0;
GLuint positionVBO = 0;

void fe::RendererOpenGL::handleCommand(const render_graph::EmptyDraw& command) {
    if (!blankVAO) {
        glCreateVertexArrays(1, &blankVAO);
        glBindVertexArray(blankVAO);

        // clang-format off
        float vertices[] = {
            -1.0f, -1.0f, 
             3.0f, -1.0f,
            -1.0f,  3.0f
        };
        // clang-format on

        glGenBuffers(1, &positionVBO);
        glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*) 0);

        glBindVertexArray(0);
    }

    glBindVertexArray(blankVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

void fe::RendererOpenGL::handleCommand(const render_graph::DrawVerticesInstanced& command) {
    GLenum render_mode{};

    // clang-format off
    switch (command.render_mode) {
        case RenderMode::POINTS        : render_mode = GL_POINTS        ; break;
        case RenderMode::LINES         : render_mode = GL_LINES         ; break;
        case RenderMode::LINE_LOOP     : render_mode = GL_LINE_LOOP     ; break;
        case RenderMode::LINE_STRIP    : render_mode = GL_LINE_STRIP    ; break;
        case RenderMode::TRIANGLES     : render_mode = GL_TRIANGLES     ; break;
        case RenderMode::TRIANGLE_STRIP: render_mode = GL_TRIANGLE_STRIP; break;
        case RenderMode::TRIANGLE_FAN  : render_mode = GL_TRIANGLE_FAN  ; break;
        default:
            fe::logging::warning("Unified -> OpenGL. fe::RendererOpenGL::handleCommand(render_graph::DrawVerticesInstanced())"
                "Unsupported render mode %i. Using GL_TRIANGLES as default",
                command.render_mode);
            render_mode = GL_TRIANGLES;
    }
    // clang-format on

    glDrawElementsInstancedBaseVertexBaseInstance(render_mode,
                                                  command.index_count,
                                                  GL_UNSIGNED_INT,
                                                  (void*) command.index_offset,
                                                  command.instance_count,
                                                  command.base_vertex,
                                                  command.base_instance);
}

void fe::RendererOpenGL::handleCommand(const render_graph::BindMesh& command) {
    auto* opengl_mesh = m_Meshes.get(command.mesh_handle);
    if (!opengl_mesh) {
        return;
    }
    glBindVertexArray(opengl_mesh->vao.get());
}
