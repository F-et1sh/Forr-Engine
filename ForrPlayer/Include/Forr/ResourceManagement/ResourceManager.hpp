/*===============================================

    Forr Engine

    File : ResourceManager.hpp
    Role : resource management system

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <filesystem>
#include "ResourceManagementContext.hpp"

namespace fe {
    struct ResourceManagerDesc {
        GraphicsBackend graphics_backend{};

        ResourceManagerDesc()  = default;
        ~ResourceManagerDesc() = default;
    };

    class FORR_API ResourceManager {
    public:
        ResourceManager(const ResourceManagerDesc& desc);
        ~ResourceManager() = default;

        void CreateDefaultResources();
        // TODO : remove
        void SetupSceneResources(const std::vector<std::filesystem::path>& resource_full_paths);

        // upload resource to the storage
        void ImportResource(const std::filesystem::path& resource_full_path);

        // upload resource to the storage and get its pointer
        template <resource::resource_t T>
        fe::pointer<T> ImportResource(const std::filesystem::path& resource_full_path);

        // TODO : provide 'ReloadResource()'

        template <resource::resource_t T>
        fe::pointer<T> CreateResource(T&& value) {
            auto& storage = this->GetStorage<T>();
            return storage.create(std::forward<T>(value));
        }

        template <resource::resource_t T>
        fe::pointer<T> CreateResource()
            requires std::default_initializable<T>
        {
            auto& storage = this->GetStorage<T>();
            return storage.create();
        }

        template <resource::resource_t T, typename... Args>
        fe::pointer<T> EmplaceResource(Args&&... args) {
            auto& storage = this->GetStorage<T>();
            return storage.emplace(std::forward<Args>(args)...);
        }

        template <resource::resource_t T>
        FORR_NODISCARD T* GetResource(fe::pointer<T> ptr) {
            auto& storage = this->GetStorage<T>();
            return storage.get(ptr);
        }

        template <resource::resource_t T>
        FORR_NODISCARD const T* GetResource(fe::pointer<T> ptr) const {
            const auto& storage = this->GetStorage<T>();
            return storage.get(ptr);
        }

        // TODO : wait till C++26
        //
        //template <resource::resource_t T>
        //FORR_NODISCARD std::optional<T&> GetResource(fe::pointer<T> ptr) {
        //    auto& storage  = this->GetStorage<T>();
        //    auto* resource = storage.get(ptr);
        //    if (!resource) return std::nullopt;
        //    return *resource;
        //}
        //
        //template <resource::resource_t T>
        //FORR_NODISCARD std::optional<const T&> GetResource(fe::pointer<T> ptr) const {
        //    const auto& storage  = this->GetStorage<T>();
        //    const auto* resource = storage.get(ptr);
        //    if (!resource) return std::nullopt;
        //    return *resource;
        //}

        // TODO : provide 'fe::ResourceStorage::GetDefaultResource<T>()'
        //
        //template <resource::resource_t T>
        //FORR_NODISCARD std::reference_wrapper<T> GetOrFallbackResource(fe::pointer<T> ptr) {
        //    auto& storage = this->GetStorage<T>();
        //    if (!storage.is_valid(ptr)) return this->GetDefaultResource<T>();
        //    return storage.get(ptr);
        //}

        //template <resource::resource_t T>
        //FORR_NODISCARD std::reference_wrapper<const T> GetOrFallbackResource(fe::pointer<T> ptr) const {
        //    auto& storage = this->GetStorage<T>();
        //    if (!storage.is_valid(ptr)) return this->GetDefaultResource<T>();
        //    return storage.get(ptr);
        //}

        template <resource::resource_t T, typename Func>
        void RunForEach(Func&& func) {
            auto& storage = this->GetStorage<T>();
            storage.for_each(func);
        }

        template <resource::resource_t T>
        FORR_NODISCARD fe::typed_pointer_storage<T>& GetStorage() {
            if constexpr (false) {
            }
#define GENERATE_STORAGES(RESOURCE_NAME)                                 \
    else if constexpr (std::is_same_v<T, fe::resource::RESOURCE_NAME>) { \
        return m_Storage##RESOURCE_NAME;                                 \
    }
            FORR_RESOURCES_LIST(GENERATE_STORAGES)
#undef GENERATE_STORAGES
            else {
                static_assert(false && "Forgot to add new resource to FORR_RESOURCES_LIST");
            }
        }

        template <resource::resource_t T>
        FORR_NODISCARD const fe::typed_pointer_storage<T>& GetStorage() const {
            return const_cast<ResourceManager*>(this)->GetStorage<T>();
        }

        template <resource::resource_t T>
        FORR_NODISCARD std::unordered_map<fe::string_hash, fe::pointer<T>>& GetHashedPathToHandleMap() {
            if constexpr (false) {
            }
#define GENERATE_STORAGES(RESOURCE_NAME)                                 \
    else if constexpr (std::is_same_v<T, fe::resource::RESOURCE_NAME>) { \
        return m_HashedPathToHandleMap##RESOURCE_NAME;                   \
    }
            FORR_RESOURCES_LIST(GENERATE_STORAGES)
#undef GENERATE_STORAGES
            else {
                static_assert(false && "Forgot to add new resource to FORR_RESOURCES_LIST");
            }
        }

        template <resource::resource_t T>
        FORR_NODISCARD const std::unordered_map<fe::string_hash, fe::pointer<T>>& GetHashedPathToHandleMap() const {
            return const_cast<ResourceManager*>(this)->GetHashedPathToHandleMap<T>();
        }

        FORR_NODISCARD const ResourceManagementContext& GetContext() const noexcept {
            return m_Context;
        }

        // TODO : change this to something more unified, like 'AllocateBufferRaw()'
        FORR_NODISCARD std::byte* AllocateMaterialBufferRaw(size_t size, size_t alignment = alignof(std::max_align_t)) {
            return this->m_MaterialsBuffer.allocate(size, alignment);
        }

        template <typename T = std::byte>
        FORR_NODISCARD std::span<T> AllocateMaterialBufferSpan(size_t size, size_t alignment = alignof(std::max_align_t)) {
            return this->m_MaterialsBuffer.allocate_span(size, alignment);
        }

        FORR_NODISCARD constexpr std::span<const std::byte> GetMaterialBufferData() const noexcept {
            return std::span{ m_MaterialsBuffer.data(), m_MaterialsBuffer.size() };
        }

    private:
        ResourceManagementContext m_Context{};

#define GENERATE_STORAGES(RESOURCE_NAME)                                                                      \
    fe::typed_pointer_storage<fe::resource::RESOURCE_NAME>                        m_Storage##RESOURCE_NAME{}; \
    std::unordered_map<fe::string_hash, fe::pointer<fe::resource::RESOURCE_NAME>> m_HashedPathToHandleMap##RESOURCE_NAME{};

        FORR_RESOURCES_LIST(GENERATE_STORAGES)
#undef GENERATE_STORAGES

        // you can call 'fe::Arena::reinitialize()' if you want increase or decrease arena size
        fe::Arena m_MaterialsBuffer{ 16 * 1024 };
    };

    // @brief marks resources loaded via this importer to destroy them while hot reloading
    //class ResourceImporterContext {
    //public:
    //    ResourceImporterContext(ResourceManager& resource_manager) : m_ResourceManager(resource_manager) {}
    //
    //private:
    //    std::reference_wrapper<ResourceManager> m_ResourceManager;
    //};
} // namespace fe
