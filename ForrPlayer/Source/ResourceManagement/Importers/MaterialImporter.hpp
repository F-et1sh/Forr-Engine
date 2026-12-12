/*===============================================

    Forr Engine

    File : MaterialImporter.hpp
    Role : imports resources and their metadata. for forr_material

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include "Forr/ResourceManagement/ResourceManager.hpp"

namespace fe {
    class MaterialImporter {
    public:
        MaterialImporter()  = default;
        ~MaterialImporter() = default;

        static fe::pointer<resource::Material> Import(ResourceManager& resource_manager, const std::filesystem::path& resource_full_path);
    };
}