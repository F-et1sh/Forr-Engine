/*===============================================

    Forr Engine

    File : IRenderer.cpp
    Role : Renderer interface

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/Graphics/IRenderer.hpp"

#include "OpenGL/RendererOpenGL.hpp"
#include "Vulkan/RendererVulkan.hpp"

std::unique_ptr<fe::IRenderer> fe::IRenderer::Create(const RendererDesc& desc, IPlatformSystem& platform_system, WindowHandle primary_window_handle, ResourceManager& resource_manager) {
    std::unique_ptr<fe::IRenderer> result{};

    switch (desc.graphics_backend) {
        case GraphicsBackend::OpenGL:
            result = std::make_unique<RendererOpenGL>(desc, platform_system, primary_window_handle, resource_manager);
            break;
        case GraphicsBackend::Vulkan:
            result = std::make_unique<RendererVulkan>(desc, platform_system, primary_window_handle, resource_manager);
            break;
        default:
            fe::logging::warning("The selected renderer backend %i was not found. Using the default one", desc.graphics_backend);

            result = std::make_unique<RendererOpenGL>(desc, platform_system, primary_window_handle, resource_manager);
            break;
    }

    return result;
}

std::expected<fe::graphics::ParameterDesc, fe::graphics::ParameterSpecializationErrors>
fe::IRenderer::BuildSpecializedParameterDesc(const shader::ReflectedDescriptor&                 reflected_descriptor,
                                             const std::vector<shader::SpecializationArgument>& specialization_arguments,
                                             const resource::ShaderFileData&                    shader_file_data) {
    fe::SlangParser slang_parser{};
    auto            result_expected = slang_parser.BuildSpecializedParameterDesc(reflected_descriptor, specialization_arguments, shader_file_data);
    if (!result_expected.has_value()) {
        fe::logging::error("'fe::IRenderer::BuildSpecializedParameterDesc()' error : %llu",
                           static_cast<size_t>(result_expected.error()));
        return std::unexpected{ fe::graphics::ParameterSpecializationErrors::COMPOSED_PROGRAM_WAS_NULLPTR };
    }
    return *result_expected;
}

