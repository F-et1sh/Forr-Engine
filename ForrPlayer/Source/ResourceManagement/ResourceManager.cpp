/*===============================================

    Forr Engine

    File : ResourceManager.cpp
    Role : resource management system

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/ResourceManagement/ResourceManager.hpp"

#include "Forr/Core/path.hpp"

#include "Importers/TextureImporter.hpp"
#include "Importers/GLTFImporter.hpp"
#include "Importers/ShaderImporter.hpp"
#include "Importers/MaterialImporter.hpp"

fe::ResourceManager::ResourceManager(const ResourceManagerDesc& desc) {
    m_Context.graphics_backend = desc.graphics_backend;
}

void fe::ResourceManager::CreateDefaultResources() {
}

void fe::ResourceManager::SetupSceneResources(const std::vector<std::filesystem::path>& resource_full_paths) {
    for (const auto& path : resource_full_paths) {
        this->ImportResource(path); // uploads resource to the storage
    }
}

#define IMPORTER_INSTANCE(T, T_IMPORTER)                                                                           \
    template <>                                                                                                    \
    FORR_API fe::pointer<T> fe::ResourceManager::ImportResource(const std::filesystem::path& resource_full_path) { \
        return T_IMPORTER::Import(*this, resource_full_path);                                                      \
    }                                                                                                              \
    template FORR_API fe::pointer<T> fe::ResourceManager::ImportResource(const std::filesystem::path& resource_full_path);

void fe::ResourceManager::ImportResource(const std::filesystem::path& resource_full_path) {
    std::filesystem::path extension = resource_full_path.extension();

    // TODO : add metadata parsing ( .forr_meta )

    if (extension == ".png") {
        std::ignore = TextureImporter::Import(*this, resource_full_path);
    }
    else if (extension == ".gltf" || extension == ".glb") {
        std::ignore = GLTFImporter::Import(*this, resource_full_path);
    }
    else if (extension.generic_u8string() == PATH.getMaterialExtension()) {
        std::ignore = MaterialImporter::Import(*this, resource_full_path);
    }
    else if (extension.generic_u8string() == PATH.getShaderExtension()) {
        std::ignore = ShaderImporter::Import(*this, resource_full_path);
    }
}

IMPORTER_INSTANCE(fe::resource::Texture, fe::TextureImporter)
IMPORTER_INSTANCE(fe::resource::Model, fe::GLTFImporter)
IMPORTER_INSTANCE(fe::resource::ShaderFileData, fe::ShaderImporter)
IMPORTER_INSTANCE(fe::resource::Material, fe::MaterialImporter)

#undef IMPORTER_INSTANCE
