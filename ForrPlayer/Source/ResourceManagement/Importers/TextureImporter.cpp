﻿/*===============================================

    Forr Engine

    File : TextureImporter.cpp
    Role : imports resources and their metadata. for textures

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "TextureImporter.hpp"

#include "stb_image.h"

fe::pointer<fe::resource::Texture> fe::TextureImporter::Import(ResourceManager& resource_manager, const std::filesystem::path& resource_full_path) {
    int            width{};
    int            height{};
    int            components{};
    unsigned char* bytes{};

    stbi_set_flip_vertically_on_load(true);
    bytes = stbi_load(resource_full_path.generic_string().c_str(), &width, &height, &components, 0);

    if (!bytes) {
        fe::logging::error("STBI -> Unified. Failed to load a texture\nPath : %s", resource_full_path.generic_string().c_str());
        return {};
    }

    fe::resource::Texture::InternalFormat internal_format{};
    fe::resource::Texture::DataFormat     data_format{};

    // clang-format off
    switch (components) {
        case 4: internal_format = fe::resource::Texture::InternalFormat::RGBA8; data_format = fe::resource::Texture::DataFormat::RGBA; break;
        case 3: internal_format = fe::resource::Texture::InternalFormat::RGB8 ; data_format = fe::resource::Texture::DataFormat::RGB ; break;
        case 2: internal_format = fe::resource::Texture::InternalFormat::RG8  ; data_format = fe::resource::Texture::DataFormat::RG  ; break;
        case 1: internal_format = fe::resource::Texture::InternalFormat::R8   ; data_format = fe::resource::Texture::DataFormat::RED ; break;
        default:
            fe::logging::error("STBI -> Unified. Failed to load a texture. Unsupported number of components %i. Using RGBA8 for internal format and RGBA for data format as default\nPath : %s", 
                components, resource_full_path.generic_string().c_str());

            internal_format = fe::resource::Texture::InternalFormat::RGBA8;
            data_format = fe::resource::Texture::DataFormat::RGBA;
    }
    // clang-format on

    fe::resource::Texture texture{};
    texture.width           = width;
    texture.height          = height;
    texture.components      = components;
    texture.internal_format = internal_format;
    texture.data_format     = data_format;

    size_t buffer_size = static_cast<size_t>(width) * height * components;
    texture.bytes      = std::make_unique<unsigned char[]>(buffer_size);
    texture.size       = buffer_size;

    // mip levels are skipped because I don't want to waste memory on it
    // 
    //Texture::MipData& mip_level0 = texture.mip_levels.emplace_back();
    //mip_level0.offset            = 0;
    //mip_level0.size              = buffer_size;
    //mip_level0.width             = width;
    //mip_level0.height            = height;

    // bytes are already checked that it is not nullptr
    std::copy(bytes, bytes + buffer_size, texture.bytes.get());

    stbi_image_free(bytes); // can be freed after copying

    auto ptr = resource_manager.CreateResource(std::move(texture));
    return ptr;
}