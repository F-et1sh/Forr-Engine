/*===============================================

    Forr Engine

    File : SlangParser.hpp
    Role : this class compiles and reflects Slang shaders.
        ShaderImporter ( primary processing ) - reflect shader data and save serialized one.
        OpenGLResourceManager/VulkanResourceManager ( secondary processing ) - merge shader's and material's serialized
            data and finally compile the shader

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once

#include "slang.h"
#include "slang-com-ptr.h"
#include "slang-com-helper.h"

#include "Forr/ResourceManagement/ResourceManager.hpp"

namespace fe {
    class SlangParser {
    public:
        enum class ShaderBuildErrors : uint8_t {
            COMPOSITION_FAILED,
            FAILED_TO_SPECIALIZE_GLOBAL_PARAMETERS
        };

        enum class ShaderFileDataErrors : uint8_t {
            FAILED_TO_LOAD_SLANG_MODULE,
            FAILED_TO_GET_SERIALIZED_DATA,
            FAILED_TO_CREATE_COMPOSED_PROGRAM
        };

        enum class ShaderSpecializationErrors : uint8_t {
            COMPOSED_PROGRAM_WAS_NULLPTR,
            WRONG_NUMBER_OF_SPECIALIZATION_PARAMETERS,
            FAILED_TO_SPECIALIZE,
            SERIALIZED_DATA_WAS_NULLPTR,
            FAILED_TO_EXTRACT_SERIALIZED_DATA,
            FAILED_TO_EXTRACT_SERIALIZED_DEPENDENCY_DATA,
            FAILED_TO_LINK,
            NOTHING_TO_SPECIALIZE
        };

        struct ShaderSourcesResult {
            shader::ProgramSources program_sources{};

            // TODO : think about unifying this. I don't like this 'DescriptorLayout' here
            struct DescriptorLayout {
                fe::hashed_string      name{};
                shader::DescriptorType descriptor_type{};
                uint32_t               binding{};
                uint32_t               set{};
            };

            std::vector<DescriptorLayout> descriptor_layouts{};

            ShaderSourcesResult()  = default;
            ~ShaderSourcesResult() = default;

            FORR_CLASS_MOVABLEONLY(ShaderSourcesResult)
        };

        struct ParameterSpace {
            slang::ParameterCategory category{ slang::ParameterCategory::DescriptorTableSlot };
            uint32_t                 base_binding{ 0 };
            uint32_t                 base_set{ 0 };
        };

    public:
        // this will use 'PATH.getShadersPath().generic_string().c_str()' if you leave the argument 'search_paths' as default
        SlangParser(std::span<const char*> full_search_paths = {});
        ~SlangParser() = default;

        FORR_CLASS_MOVABLE(SlangParser)
        FORR_CLASS_NONCOPYABLE(SlangParser)

        // TODO : firstly pass whole 'fe::PipelineDesc', then collapse this function, making the class more modular
        FORR_NODISCARD static std::expected<ShaderSourcesResult, ShaderBuildErrors> BuildShaderSources(const graphics::PipelineDesc& pipeline_desc, const ResourceManager& resource_manager);

        // TODO : return whole 'resource::ShaderFileData', then collapse this function, making the class more modular
        FORR_NODISCARD static std::expected<resource::ShaderFileData, ShaderFileDataErrors> BuildShaderFileData(const std::filesystem::path& resource_full_path);

        FORR_NODISCARD static std::expected<graphics::ParameterDesc, ShaderSpecializationErrors> BuildSpecializedParameterDesc(const shader::ReflectedDescriptor&                 reflected_descriptor,
                                                                                                                               const std::vector<shader::SpecializationArgument>& specialization_arguments,
                                                                                                                               const resource::ShaderFileData&                    shader_file_data);

    private:
        FORR_NODISCARD static slang::IModule* findLoadedModule(slang::ISession*             session,
                                                               std::string_view             module_name,
                                                               const std::filesystem::path& full_path);

        // TODO : provide this
        //
        //FORR_NODISCARD static std::expected<slang::IModule*, > getModule(slang::ISession*             session,
        //                                                                 std::string_view             module_name,
        //                                                                 const std::filesystem::path& full_path);

        FORR_NODISCARD static std::expected<Slang::ComPtr<slang::IComponentType>,
                                            ShaderSpecializationErrors>
        specialize(const std::vector<shader::SpecializationArgument>& specialization_arguments, slang::IComponentType* composed_program, std::vector<slang::IComponentType*>& component_types);

        // this reflects descriptors and push constants
        static void parseVariableRecursive(slang::VariableLayoutReflection*             variable_layout,
                                           std::vector<shader::ReflectedDescriptor>&    descriptor_layouts,
                                           std::vector<shader::ReflectedPushConstants>& push_constants_layouts,
                                           ParameterSpace                               parameter_space);

        static void parseDescriptorTable(slang::VariableLayoutReflection* variable_layout, shader::ReflectedDescriptor& dst_descriptor, ParameterSpace parameter_space);
        static void parsePushConstants(slang::VariableLayoutReflection* variable_layout, shader::ReflectedPushConstants& dst_push_constants);

        // @param reflected_member if this 'dst_reflected_data_node' from the 'fe::shader::ReflectedMember', then pass the parent. this is needed to define 'fe::shader::ReflectedMember::offset'. 'nullptr' by default
        static void parseMemberRecursive(slang::VariableLayoutReflection* variable_layout, shader::ReflectedDataNode& dst_reflected_data_node, shader::ReflectedMember* reflected_member = nullptr);
        static void parseMemberRecursive(slang::TypeLayoutReflection* type_layout, shader::ReflectedDataNode& dst_reflected_data_node);

        static void mapMatrix(slang::TypeLayoutReflection* type_layout, shader::ValueType& type);
        static void mapVector(slang::TypeLayoutReflection* type_layout, shader::ValueType& type);
        static void mapScalar(slang::TypeLayoutReflection* type_layout, shader::ValueType& type);

    private:
        static Slang::ComPtr<slang::IGlobalSession>& getGlobalSession() {
            static Slang::ComPtr<slang::IGlobalSession> S_GLOBAL_SESSION{};
            return S_GLOBAL_SESSION;
        }

        static Slang::ComPtr<slang::ISession>& getSession() {
            static Slang::ComPtr<slang::ISession> S_SESSION{};
            return S_SESSION;
        }

    private:
        static constexpr std::string_view S_UNKNOWN_VARIABLE_NAME{ "[UNKNOWN]" };
    };
} // namespace fe
