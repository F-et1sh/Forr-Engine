/*===============================================

    Forr Engine

    File : DefaultRenderPasses.hpp
    Role : render passes that provided by the engine

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/Core/path.hpp"

#include "Forr/ECS/Components.hpp"
#include "DefaultPipelineBuilders.hpp"

namespace fe {
    struct ShadowPassData {
        graphics::PipelineHandle pipeline_handle{};

        graphics::ParameterHandle model_matrices_parameter_id{};
        std::vector<glm::mat4>    data{};

        graphics::ParameterHandle light_projection_parameter{};
    };

    struct ShadowPass {
        static void Setup(RenderGraphBuilder& builder, ShadowPassData& pass_data) {
            builder.createImage(render_graph::ImageDesc{
                .handle     = fe::make_hash("ShadowMap"),
                .type       = render_graph::ImageType::IMAGE_TYPE_2D,
                .format     = render_graph::Format::D32_SFLOAT,
                .extent     = glm::ivec3{ 4096, 4096, 1 },
                .mip_levels = 1,
                .usage      = render_graph::ImageUsageBits::DEPTH_STENCIL });

            builder.writeImage(fe::make_hash("ShadowMap"), ResourceState::DEPTH_WRITE);

            fe::pointer<resource::ShaderFileData> shader_file_data_ptr = builder.resource_manager.ImportResource<resource::ShaderFileData>(PATH.getShadersPath() / "Shadow\\Shadow.slang");
            resource::ShaderFileData&             shader_file_data     = *builder.resource_manager.GetResource(shader_file_data_ptr);

            { // model matrices
                auto parameter_desc_expected = graphics::ParameterDesc::from("g_ModelMatrices", shader_file_data.descriptor_layouts);
                if (!parameter_desc_expected.has_value()) {
                    switch (parameter_desc_expected.error()) {
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_FIND_DESCRIPTOR:
                            builder.assertError("Failed to find descriptor");
                            break;
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_GET_SHADER_FILE_DATA_RESOURCE:
                            builder.assertError("Failed to find shader file data resource");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                auto parameter_expected = builder.renderer.CreateParameter(parameter_desc_expected.value());
                if (!parameter_expected.has_value()) {
                    switch (parameter_expected.error()) {
                        case graphics::ParameterCreationErrors::FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR:
                            builder.assertError("Forgot to specialize a generic descriptor");
                            break;
                        case graphics::ParameterCreationErrors::MAPPED_MEMORY_WAS_NULLPTR:
                            builder.assertError("Mapped memory was nullptr");
                            break;
                        case graphics::ParameterCreationErrors::UNSUPPORTED_DESCRIPTOR_TYPE:
                            builder.assertError("Unsupported descriptor type");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                pass_data.model_matrices_parameter_id = parameter_expected.value();
            }
            { // light projection
                auto parameter_desc_expected = graphics::ParameterDesc::from("g_LightProjection", shader_file_data.descriptor_layouts);
                if (!parameter_desc_expected.has_value()) {
                    switch (parameter_desc_expected.error()) {
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_FIND_DESCRIPTOR:
                            builder.assertError("Failed to find descriptor");
                            break;
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_GET_SHADER_FILE_DATA_RESOURCE:
                            builder.assertError("Failed to find shader file data resource");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                auto parameter_expected = builder.renderer.CreateParameter(parameter_desc_expected.value());
                if (!parameter_expected.has_value()) {
                    switch (parameter_expected.error()) {
                        case graphics::ParameterCreationErrors::FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR:
                            builder.assertError("Forgot to specialize a generic descriptor");
                            break;
                        case graphics::ParameterCreationErrors::MAPPED_MEMORY_WAS_NULLPTR:
                            builder.assertError("Mapped memory was nullptr");
                            break;
                        case graphics::ParameterCreationErrors::UNSUPPORTED_DESCRIPTOR_TYPE:
                            builder.assertError("Unsupported descriptor type");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                pass_data.light_projection_parameter = parameter_expected.value();
            }

            graphics::PipelineDesc pipeline_desc{};
            pipeline_desc.entry_points.emplace_back("vertexMain");
            pipeline_desc.entry_points.emplace_back("fragmentMain");
            pipeline_desc.shader_file_data_ptrs.emplace_back(shader_file_data_ptr);

            auto pipeline_expected = builder.renderer.CreatePipeline(pipeline_desc);
            if (!pipeline_expected) {
                builder.assertFatal("Failed to create");
                return;
            }

            pass_data.pipeline_handle = pipeline_expected.value();

            pass_data.data.resize(256);
            pass_data.data[0] = glm::mat4{ 1.0f };
            pass_data.data[1] = glm::mat4{ 1.0f };
            pass_data.data[2] = glm::mat4{ 1.0f };
        }

        static void Execute(RenderGraphContext& context, ShadowPassData& pass_data) {
            //auto transform_view = context.render_registry.view<component::LocalToWorld>();
            //transform_view.each([&pass_data, i = 0](const component::LocalToWorld& local_to_world_component) mutable {
            //    pass_data.data[i] = local_to_world_component.matrix;
            //    i                 = (i + 1) % 2;
            //});

            //context.BindPipeline(pass_data.pipeline_handle);

            //context.BindBuffer(pass_data.model_matrices_parameter_id);
            //context.BindBuffer(pass_data.light_projection_parameter);

            //context.WriteBuffer(pass_data.model_matrices_parameter_id, pass_data.data);

            //auto        light_entity    = context.render_registry.view<component::Light>().back();
            //const auto& light_component = context.render_registry.get<component::Light>(light_entity);

            //context.WriteBuffer(pass_data.light_projection_parameter, std::as_bytes(std::span{ &light_component.transform, 1 }));

            //auto models_view = context.render_registry.view<component::Model>();
            //models_view.each([&context, i = 0](const component::Model& model_component) mutable {
            //    context.DrawModel(model_component.model_ptr, i);
            //    i = (i + 1) % 2;
            //});
        }
    };

    struct ForwardPassData { // everything is temp
        graphics::PipelineHandle pipeline_id{};

        fe::pointer<resource::Material> default_material_ptr{};

        graphics::ParameterHandle light_projection_parameter{};
        graphics::ParameterHandle model_matrices_parameter_id{};
        std::vector<glm::mat4>    data{};

        struct alignas(16) PBRMaterialData {
            uint64_t  base_color_texture_handle{};
            glm::vec4 base_color_factor{};
        };
        graphics::ParameterHandle materials_parameter_id{};
        std::vector<std::byte>    materials_data{};

        struct alignas(16) GlobalData {
            glm::mat4 view{};
            glm::mat4 projection{};

            GlobalData() = default;
        };
        graphics::ParameterHandle global_data_parameter_id{};
        std::vector<std::byte>    global_data_as_bytes{};
    };
    struct ForwardPass {
        static void Setup(RenderGraphBuilder& builder, ForwardPassData& pass_data) { // setup can be called twice
            //builder.writeToScreen(true);
            builder.createImage(render_graph::ImageDesc{
                .handle     = fe::make_hash("RenderTarget"),
                .type       = render_graph::ImageType::IMAGE_TYPE_2D,
                .format     = render_graph::Format::RGBA8_UNORM,
                .extent     = glm::ivec3{ 1920, 1080, 1 },
                .mip_levels = 1,
                .usage      = render_graph::ImageUsageBits::RENDER_TARGET });

            builder.createImage(render_graph::ImageDesc{
                .handle     = fe::make_hash("Depth"),
                .type       = render_graph::ImageType::IMAGE_TYPE_2D,
                .format     = render_graph::Format::D32_SFLOAT,
                .extent     = glm::ivec3{ 1920, 1080, 1 },
                .mip_levels = 1,
                .usage      = render_graph::ImageUsageBits::DEPTH_STENCIL });

            builder.writeImage(fe::make_hash("RenderTarget"), ResourceState::RENDER_TARGET);
            builder.writeImage(fe::make_hash("Depth"), ResourceState::DEPTH_WRITE);
            builder.readImage(fe::make_hash("ShadowMap"), ResourceState::SHADER_READ_ONLY);

            fe::pointer<resource::ShaderFileData> shader_file_data_ptr = builder.resource_manager.ImportResource<resource::ShaderFileData>(PATH.getShadersPath() / "Default\\PBRMaterial\\PBRMaterial.slang");
            resource::ShaderFileData&             shader_file_data     = *builder.resource_manager.GetResource(shader_file_data_ptr);

            auto parameter_desc_expected = graphics::ParameterDesc::from("g_ModelMatrices", shader_file_data.descriptor_layouts);
            if (!parameter_desc_expected.has_value()) {
                switch (parameter_desc_expected.error()) {
                    case graphics::ParameterDesc::ConversionErrors::FAILED_TO_FIND_DESCRIPTOR:
                        builder.assertError("Failed to find descriptor");
                        break;
                    case graphics::ParameterDesc::ConversionErrors::FAILED_TO_GET_SHADER_FILE_DATA_RESOURCE:
                        builder.assertError("Failed to find shader file data resource");
                        break;
                    default:
                        builder.assertFatal("Unknown error");
                        return;
                }
            }
            auto parameter_expected = builder.renderer.CreateParameter(parameter_desc_expected.value());
            if (!parameter_expected.has_value()) {
                switch (parameter_expected.error()) {
                    case graphics::ParameterCreationErrors::FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR:
                        builder.assertError("Forgot to specialize a generic descriptor");
                        break;
                    case graphics::ParameterCreationErrors::MAPPED_MEMORY_WAS_NULLPTR:
                        builder.assertError("Mapped memory was nullptr");
                        break;
                    case graphics::ParameterCreationErrors::UNSUPPORTED_DESCRIPTOR_TYPE:
                        builder.assertError("Unsupported descriptor type");
                        break;
                    default:
                        builder.assertFatal("Unknown error");
                        return;
                }
            }
            pass_data.model_matrices_parameter_id = parameter_expected.value();
            {
                auto it = std::ranges::find_if(shader_file_data.descriptor_layouts, [](const auto& e) -> bool {
                    return e.data.name == "g_MaterialsRawData";
                });

                if (it == shader_file_data.descriptor_layouts.end()) {
                    builder.assertFatal("Failed to find parameter for g_MaterialsRawData");
                    return;
                }

                // TODO :
                //
                //builder.renderer.SpecializeParameter(*it, "OpenGLBuffer");

                shader::ReflectedDescriptor specialized_parameter{ *it };
                specialized_parameter.descriptor_type = shader::DescriptorType::STORAGE_BUFFER;
                specialized_parameter.data.array_size      = 0;
                specialized_parameter.data.size            = 0;

                auto model_matrices_parameter_expected = builder.renderer.CreateParameter(graphics::ParameterDesc::from(specialized_parameter));
                if (!model_matrices_parameter_expected.has_value()) {
                    builder.assertFatal("Failed to create parameter for g_MaterialsRawData");
                    return;
                }
                pass_data.materials_parameter_id = model_matrices_parameter_expected.value();
            }
            {
                auto it = std::ranges::find_if(shader_file_data.descriptor_layouts, [](const auto& e) -> bool {
                    return e.data.name == "g_GlobalData";
                });

                if (it == shader_file_data.descriptor_layouts.end()) {
                    builder.assertFatal("Failed to find parameter for g_GlobalData");
                    return;
                }

                auto model_matrices_parameter_expected = builder.renderer.CreateParameter(graphics::ParameterDesc::from(*it));
                if (!model_matrices_parameter_expected.has_value()) {
                    builder.assertFatal("Failed to create parameter for g_GlobalData");
                    return;
                }
                pass_data.global_data_parameter_id = model_matrices_parameter_expected.value();
            }
            { // light projection
                auto parameter_desc_expected = graphics::ParameterDesc::from("g_LightProjection", shader_file_data.descriptor_layouts);
                if (!parameter_desc_expected.has_value()) {
                    switch (parameter_desc_expected.error()) {
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_FIND_DESCRIPTOR:
                            builder.assertError("Failed to find descriptor");
                            break;
                        case graphics::ParameterDesc::ConversionErrors::FAILED_TO_GET_SHADER_FILE_DATA_RESOURCE:
                            builder.assertError("Failed to find shader file data resource");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                auto parameter_expected = builder.renderer.CreateParameter(parameter_desc_expected.value());
                if (!parameter_expected.has_value()) {
                    switch (parameter_expected.error()) {
                        case graphics::ParameterCreationErrors::FORGOT_TO_SPECIALIZE_GENERIC_DESCRIPTOR:
                            builder.assertError("Forgot to specialize a generic descriptor");
                            break;
                        case graphics::ParameterCreationErrors::MAPPED_MEMORY_WAS_NULLPTR:
                            builder.assertError("Mapped memory was nullptr");
                            break;
                        case graphics::ParameterCreationErrors::UNSUPPORTED_DESCRIPTOR_TYPE:
                            builder.assertError("Unsupported descriptor type");
                            break;
                        default:
                            builder.assertFatal("Unknown error");
                            return;
                    }
                }
                pass_data.light_projection_parameter = parameter_expected.value();
            }

            resource::Material pbr_material{};
            pbr_material.layout_key                          = { .shader_file_data_ptr = shader_file_data_ptr, .structure_layout_storage_index = 0 };
            pbr_material.pipeline_flags_override.cull_enable = false;
            pbr_material.pipeline_flags_override.cull_mode   = CullMode::NONE;

            fe::pointer<resource::Material> pbr_material_ptr = builder.resource_manager.CreateResource(std::move(pbr_material));

            auto pipeline_result = PBRPipelineBuilder::Build(shader_file_data_ptr,
                                                             pbr_material_ptr,
                                                             builder.resource_manager,
                                                             builder.renderer);
            if (pipeline_result.has_value()) {
                pass_data.pipeline_id = pipeline_result.value();
            }
            else {
                const auto& error             = pipeline_result.error();
                std::string error_code_string = std::to_string(static_cast<const uint8_t>(error.error_code));
                std::string error_string      = "Failed to create PBR effect material\nError code : " + error_code_string;

                if (error.detailed_message.has_value()) {
                    error_string += "\nAdditional message :\n";

                    const auto& detailed_message = error.detailed_message.value();
                    if (std::holds_alternative<graphics::PipelineCreationErrors>(detailed_message)) {
                        const auto& value = std::get<graphics::PipelineCreationErrors>(detailed_message);
                        error_string += std::to_string(static_cast<const uint8_t>(value));
                    }
                    else if (std::holds_alternative<graphics::ParameterCreationErrors>(detailed_message)) {
                        const auto& value = std::get<graphics::ParameterCreationErrors>(detailed_message);
                        error_string += std::to_string(static_cast<const uint8_t>(value));
                    }
                    else if (std::holds_alternative<std::string>(detailed_message)) {
                        const auto& value = std::get<std::string>(detailed_message);
                        error_string += value;
                    }
                }

                builder.assertFatal(error_string);
                return;
            }

            pass_data.default_material_ptr = pbr_material_ptr;

            pass_data.data.resize(256);
            pass_data.data[0] = glm::mat4{ 1.0f };
            pass_data.data[1] = glm::mat4{ 1.0f };
            pass_data.data[2] = glm::mat4{ 1.0f };

            std::vector<ForwardPassData::PBRMaterialData> all_materials(3);
            all_materials[0].base_color_texture_handle = 4294969866 + 2;
            all_materials[0].base_color_factor         = glm::vec4(1.0f);

            all_materials[1].base_color_texture_handle = 4294969865 + 2;
            all_materials[1].base_color_factor         = glm::vec4(1.0f);

            all_materials[2].base_color_texture_handle = 4294969867 + 2;
            all_materials[2].base_color_factor         = glm::vec4(1.0f);

            pass_data.materials_data.resize(sizeof(ForwardPassData::PBRMaterialData) * all_materials.size());
            memcpy(&pass_data.materials_data[0], all_materials.data(), sizeof(ForwardPassData::PBRMaterialData) * all_materials.size());

            //glm::mat4 proj = glm::ortho(-35.0f, 35.0f, -35.0f, 35.0f, 0.001f, 1000.0f);
            //glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 2.0f, -2.0f), glm::vec3{}, glm::vec3(0.0f, 1.0f, 0.0f));

            ForwardPassData::GlobalData global_data{};
            global_data.view = glm::lookAt(glm::vec3(8.0f, 3.0f, 5.0f),
                                           glm::vec3(-1.0f, -1.0f, 0.0f),
                                           glm::vec3(0.0f, 1.0f, 0.0f));

            global_data.projection = glm::perspective(glm::radians(45.0f),
                                                      1920.0f / 1080.0f,
                                                      0.1f,
                                                      1000.0f);

            pass_data.global_data_as_bytes.resize(sizeof(ForwardPassData::GlobalData));
            memcpy(&pass_data.global_data_as_bytes[0], &global_data, sizeof(ForwardPassData::GlobalData));
        }

        static void Execute(RenderGraphContext& context, ForwardPassData& pass_data) {
            //auto camera_view = context.render_registry.view<component::ViewProjection>();
            //for (auto entity : camera_view) {
            //    const auto& camera_component = context.render_registry.get<component::ViewProjection>(entity);

            //    ForwardPassData::GlobalData global_data{};
            //    global_data.view       = camera_component.view;
            //    global_data.projection = camera_component.projection;

            //    pass_data.global_data_as_bytes.resize(sizeof(ForwardPassData::GlobalData));
            //    memcpy(&pass_data.global_data_as_bytes[0], &global_data, sizeof(ForwardPassData::GlobalData));
            //}

            //auto transform_view = context.render_registry.view<component::LocalToWorld>();
            //transform_view.each([&pass_data, i = 0](const component::LocalToWorld& local_to_world_component) mutable {
            //    pass_data.data[i] = local_to_world_component.matrix;
            //    i                 = (i + 1) % 2;
            //});

            //context.BindPipeline(pass_data.pipeline_id);

            //context.BindBuffer(pass_data.model_matrices_parameter_id);
            //context.BindBuffer(pass_data.global_data_parameter_id);
            //context.BindBuffer(pass_data.materials_parameter_id);
            //context.BindBuffer(pass_data.light_projection_parameter);

            //context.WriteBuffer(pass_data.model_matrices_parameter_id, pass_data.data);
            //context.WriteBuffer(pass_data.materials_parameter_id, pass_data.materials_data);
            //context.WriteBuffer(pass_data.global_data_parameter_id, pass_data.global_data_as_bytes);

            //auto        light_entity    = context.render_registry.view<component::Light>().back();
            //const auto& light_component = context.render_registry.get<component::Light>(light_entity);

            //context.WriteBuffer(pass_data.light_projection_parameter, std::as_bytes(std::span{ &light_component.transform, 1 }));

            //auto models_view = context.render_registry.view<component::Model>();
            //models_view.each([&context, i = 0](const component::Model& model_component) mutable {
            //    context.DrawModel(model_component.model_ptr, i);
            //    i = (i + 1) % 2;
            //});
        }

        ForwardPass()  = default;
        ~ForwardPass() = default;
    };

    struct PostProcessPassData {
        graphics::PipelineHandle  pipeline_handle{};
        graphics::ParameterHandle time_parameter_handle{};

        float time{};
    };

    struct PostProcessPass {
        static void Setup(RenderGraphBuilder& builder, PostProcessPassData& pass_data) {
            builder.writeToScreen(true);
            builder.readImage(fe::make_hash("RenderTarget"), ResourceState::SHADER_READ_ONLY);
            builder.readImage(fe::make_hash("ShadowMap"), ResourceState::SHADER_READ_ONLY);
            builder.readImage(fe::make_hash("Depth"), ResourceState::DEPTH_READ);

            fe::pointer<resource::ShaderFileData> shader_file_data_ptr = builder.resource_manager.ImportResource<resource::ShaderFileData>(PATH.getShadersPath() / "PostProcess" / "PostProcess.slang");

            graphics::PipelineDesc pipeline_desc{};
            pipeline_desc.entry_points.emplace_back("vertexMain");
            pipeline_desc.entry_points.emplace_back("fragmentMain");
            pipeline_desc.shader_file_data_ptrs.emplace_back(shader_file_data_ptr);

            auto pipeline_expected = builder.renderer.CreatePipeline(pipeline_desc);
            if (!pipeline_expected) {
                builder.assertFatal("Failed to create");
                return;
            }

            pass_data.pipeline_handle = pipeline_expected.value();

            resource::ShaderFileData& shader_file_data = *builder.resource_manager.GetResource(shader_file_data_ptr);
            pass_data.time_parameter_handle            = *builder.renderer.CreateParameter(graphics::ParameterDesc{ graphics::ParameterDesc::from(shader_file_data.descriptor_layouts[0]) });
        }

        static void Execute(RenderGraphContext& context, PostProcessPassData& pass_data) {
            pass_data.time++;

            context.BindBuffer(pass_data.time_parameter_handle);
            context.WriteBuffer(pass_data.time_parameter_handle, std::as_bytes(std::span(&pass_data.time, 1)));

            context.BindPipeline(pass_data.pipeline_handle);

            context.AddCommand(render_graph::EmptyDraw{});
        }
    };

} // namespace fe
