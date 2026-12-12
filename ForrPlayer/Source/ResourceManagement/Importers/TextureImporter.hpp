/*===============================================

    Forr Engine

    File : TextureImporter.hpp
    Role : imports resources and their metadata. for textures

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/ResourceManagement/ResourceManager.hpp"

namespace fe {
    class TextureImporter {
    public:
        TextureImporter()  = default;
        ~TextureImporter() = default;

        static fe::pointer<resource::Texture> Import(ResourceManager& resource_manager, const std::filesystem::path& resource_full_path);
    };
} // namespace fe
