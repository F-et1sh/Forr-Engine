/*===============================================

    Forr Engine

    File : dll_api.hpp
    Role : provides an interface to register a dll module ( a game or a mod )
           and unified function to load, unload and get symbol addresses from the loaded dll

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <memory>
#include <utility>
#include <filesystem>
#include <expected>
#include <functional>
#include <vector>
#include <ranges>
#include <type_traits>

#include "attributes.hpp"
#include "context.hpp"
#include "string.hpp"
#include "unique_handle.hpp"
#include "path.hpp"

namespace fe::dll_api {
    using library_handle_raw = void*;
    using symbol_handle_raw  = void*;

    enum class library_loading_error : uint8_t {
        PATH_WAS_EMPTY,
        WRONG_PATH_EXTENSION,
        FAILED_TO_LOAD_LIBRARY
    };

    enum class symbol_getting_error : uint8_t {
        LIBRARY_HANDLE_WAS_NULL,
        SYMBOL_NAME_WAS_EMPTY,
        SYMBOL_NOT_FOUND
    };

    FORR_NODISCARD FORR_API std::expected<library_handle_raw, library_loading_error> load_library_raw(const std::filesystem::path& full_path);
    FORR_NODISCARD FORR_API std::expected<symbol_handle_raw, symbol_getting_error> get_symbol_address_raw(library_handle_raw loaded_library_handle, std::string_view symbol_name);
    // @returns 'false', if 'library_handle_raw' was null or if something went wrong
    FORR_API bool free_library_raw(library_handle_raw loaded_library_handle);

    struct load_library_safe_result {
        library_handle_raw    library_handle_raw{};
        std::filesystem::path library_temp_path{};
    };

    struct library_safe_loading_error {
        library_loading_error library_raw_loading_error{};
        std::filesystem::path library_temp_path{};
    };

    // @brief copies the dll file of the library into temp directory and loads it, instead of just loading the original dll file
    FORR_NODISCARD FORR_API std::expected<load_library_safe_result, library_safe_loading_error> load_library_safe(const std::filesystem::path& full_path);

    struct deleter {
        void operator()(void* ptr) const noexcept {
            if (ptr) fe::dll_api::free_library_raw(ptr);
        }
    };
    using library_handle = std::unique_ptr<void, deleter>;

    class module_context; // forward declaration

    // game or mod
    struct application_desc {
        using on_initialize_func = void (*)(context&, module_context&);
        using on_update_func     = void (*)(context&, module_context&);
        using on_release_func    = void (*)(context&, module_context&);

        string_raw name{};
        bool       is_primary{};

        on_initialize_func on_initialize{};
        on_update_func     on_update{};
        on_release_func    on_release{};
    };

    using create_application_desc_func                                  = application_desc* (*) ();
    inline constexpr std::string_view create_application_desc_func_name = "create_application_desc";

    // @brief RAII class to track loaded dll library's interactions with the engine;
    // adding a render pass to the render graph, for example. this class guarantees that 'fe::RenderGraph::RemovePass()'
    // will called before the library unloaded
    class module_context {
    private:
        using user_data_deleter_func = void (*)(void*);

    public:
        module_context() = default;
        module_context(library_handle_raw library_handle_raw) : m_library_handle(library_handle_raw) {}
        module_context(library_handle loaded_library_handle) : m_library_handle(std::move(loaded_library_handle)) {}
        // @brief this constructor automatically copies the library's dll file into temp directory,
        // so you will be able to change the dll file, while the application runs
        explicit module_context(const std::filesystem::path& library_full_path) {
            auto library_result = load_library_safe(library_full_path);
            if (!library_result.has_value()) {
                const auto& error = library_result.error();

                fe::logging::error("Failed to load the library\nCopied to path : %s\nOriginal path : %s\nError code : %llu",
                                   error.library_temp_path.generic_u8string().c_str(),
                                   library_full_path.generic_u8string().c_str(),
                                   static_cast<uint64_t>(error.library_raw_loading_error));
                return;
            }

            const auto& value = library_result.value();

            m_library_handle        = library_handle{ value.library_handle_raw };
            m_library_temp_path     = value.library_temp_path;
            m_library_original_path = library_full_path;
        }
        ~module_context() {
            this->unload();
        }

        FORR_CLASS_NONCOPYABLE(module_context)

        module_context(module_context&& other) noexcept
            : m_library_temp_path(std::move(other.m_library_temp_path)),
              m_library_original_path(std::move(other.m_library_original_path)),
              m_library_handle(std::move(other.m_library_handle)),
              m_application_desc(std::exchange(other.m_application_desc, nullptr)),
              m_cleanup(std::move(other.m_cleanup)) {}

        module_context& operator=(module_context&& other) noexcept {
            if (this != &other) {
                this->unload();

                m_library_temp_path     = std::move(other.m_library_temp_path);
                m_library_original_path = std::move(other.m_library_original_path);
                m_library_handle        = std::move(other.m_library_handle);
                m_application_desc      = std::exchange(other.m_application_desc, nullptr);
                m_cleanup               = std::move(other.m_cleanup);
            }
            return *this;
        }

        void load_application_desc_symbol() {
            auto symbol_address_result = fe::dll_api::get_symbol_address_raw(this->get_library_handle_raw(), create_application_desc_func_name);
            if (!symbol_address_result.has_value()) {
                fe::logging::error("Failed to get the symbol address\nTemp path : %s\nOriginal path : %s\nSymbol name : %s\nError code : %llu",
                                   m_library_temp_path.generic_u8string().c_str(),
                                   m_library_original_path.generic_u8string().c_str(),
                                   create_application_desc_func_name.data(),
                                   static_cast<uint64_t>(symbol_address_result.error()));
                return;
            }
            auto create_application_desc_func_raw_ptr = reinterpret_cast<create_application_desc_func>(symbol_address_result.value());
            m_application_desc                        = create_application_desc_func_raw_ptr();
            if (!m_application_desc) {
                fe::logging::error("Returned application desc was nullptr\nTemp path : %s\nOriginal path : %s\nSymbol name : %s",
                                   m_library_temp_path.generic_u8string().c_str(),
                                   m_library_original_path.generic_u8string().c_str(),
                                   create_application_desc_func_name.data());
                return;
            }

            auto log_warning_lambda = [&](std::string_view function_name) {
                std::string message{ function_name };
                message += " function of returned application desc was nullptr\nTemp path : %s\nOriginal path : %s\nSymbol name : %s";

                fe::logging::warning(message.c_str(),
                                     m_library_temp_path.generic_u8string().c_str(),
                                     m_library_original_path.generic_u8string().c_str(),
                                     create_application_desc_func_name.data());
            };

            if (!m_application_desc->on_initialize) {
                log_warning_lambda("on_initialize()");
            }

            if (!m_application_desc->on_update) {
                log_warning_lambda("on_update()");
            }

            if (!m_application_desc->on_release) {
                log_warning_lambda("on_release()");
            }
        }

        void initialize_application(fe::context& context) {
            m_application_desc->on_initialize(context, *this);
        }

        void update_application(fe::context& context) {
            m_application_desc->on_update(context, *this);
        }

        void release_application(fe::context& context) {
            m_application_desc->on_release(context, *this);
        }

        // @brief if the dll file of the library has changed, then release the application
        // ( call all lambdas added via 'module_context::on_unload()' and call its on_release() ) and load it over again, calling its on_initialize()
        void reload_if_changed(fe::context& context) {
            if (!std::filesystem::exists(m_library_original_path)) {
                fe::logging::error("Failed to check dll's file for update. The file doesn't exist\nPath : %s",
                                   m_library_original_path.generic_u8string().c_str());
                return;
            }

            if (!std::filesystem::exists(m_library_temp_path) ||
                std::filesystem::last_write_time(m_library_temp_path) < std::filesystem::last_write_time(m_library_original_path)) {

                auto library_result = load_library_safe(m_library_original_path);
                if (!library_result.has_value()) {
                    const auto& error = library_result.error();

                    fe::logging::error("Failed to update the module context. Failed to load the library\nTemp path : %s\nOriginal path : %s\nError code : %llu",
                                       error.library_temp_path.generic_u8string().c_str(),
                                       m_library_original_path.generic_u8string().c_str(),
                                       static_cast<uint64_t>(error.library_raw_loading_error));
                    return;
                }

                const auto& value = library_result.value();

                this->release_application(context);
                this->unload();
                m_library_handle    = library_handle{ value.library_handle_raw };
                m_library_temp_path = value.library_temp_path;
                this->load_application_desc_symbol();
                this->initialize_application(context);
            }
        }

        // @brief takes ownership of a move-only RAII handle and tracks its lifetime;
        // this function moves your scoped handle ( created via 'fe::create_unique_handle' ) and tracks its lifetime;
        // you can use it to not create a field for every scoped handle you have to track
        //
        // @tparam ScopedHandleT a move-only handle type, usually created via 'fe::create_unique_handle'
        //
        // @param scoped_handle the scoped handle to take ownership of
        //
        // @returns lvalue reference of the stored handle
        template <typename ScopedHandleT>
            requires(!std::is_lvalue_reference_v<ScopedHandleT>)
        ScopedHandleT& own_scoped(ScopedHandleT&& scoped_handle) {
            auto           ptr = std::make_unique<ScopedHandleT>(std::forward<ScopedHandleT>(scoped_handle));
            ScopedHandleT& ref = *ptr;
            m_cleanup.emplace_back([p = std::move(ptr)]() {});
            return ref;
        }

        // @brief add a lambda that will be called in the destructor
        template <typename Fn>
        void on_unload(Fn&& fn) {
            m_cleanup.emplace_back(std::forward<Fn>(fn));
        }

        // @brief frees the user data,
        // calls all lambdas added via 'module_context::on_unload()' ( this function runs them in reverse order ),
        // sets the saved application desc,
        // that've been loaded from 'load_application_desc_symbol()', as 'nullptr'
        // and free the library handle
        // note that this function does not call the 'module_context::release_application()' - you have to call it yourself
        void unload() {
            this->free_user_data();
            for (auto& fn : std::views::reverse(m_cleanup)) {
                fn();
            }
            m_cleanup.clear();
            m_application_desc = nullptr;
            m_library_handle.reset();
        }

        // @brief get raw loaded dll library's handle
        //
        // @returns raw library handle
        library_handle_raw get_library_handle_raw() const noexcept {
            return m_library_handle.get();
        }

        // @brief allocates memory for your context object.
        // you can use this "user data" as your context, if you have to place to put your objects
        //
        // @tparam UserDataT type of your structure with your context object.
        // this gives you an opportunity to create a structure, put some 'render_system', 'game_config' there and store it here
        //
        // @param args arguments to pass into the constructor of your context object ( 'UserDataT' )
        //
        // @returns raw pointer to the allocated object
        template <typename UserDataT, typename... Args>
        UserDataT* create_user_data(Args&&... args) {
            using clean_t = std::decay_t<UserDataT>;
            m_user_data = std::unique_ptr<void, user_data_deleter_func>(new clean_t(std::forward<Args>(args)...), [](void* ptr) { std::destroy_at(reinterpret_cast<UserDataT*>(ptr)); });
            return this->get_user_data<clean_t>();
        }

        // @brief gives you the allocated ( via the 'module_context::create_user_data<>()' ) context object
        //
        // @tparam UserDataT type of your structure with your objects.
        // this gives you an opportunity to create a structure, put some 'render_system', 'game_config' there and store it here
        //
        // @returns raw pointer to the allocated context object
        template <typename UserDataT>
        UserDataT* get_user_data() const noexcept {
            return static_cast<UserDataT*>(m_user_data.get());
        }

        // @brief destroys the allocated ( via the 'module_context::create_user_data<>()' ) context object
        // note that this function will be called automatically, if you won't
        void free_user_data() noexcept {
            m_user_data.reset();
        }

    private:
        std::filesystem::path m_library_temp_path{};
        std::filesystem::path m_library_original_path{};

        library_handle    m_library_handle{};
        application_desc* m_application_desc{};

        std::vector<std::move_only_function<void()>> m_cleanup{};

        std::unique_ptr<void, user_data_deleter_func> m_user_data{ nullptr, [](void*) {} };
    };

} // namespace fe::dll_api

#ifdef _WIN32
#define FORR_MODULE_EXPORT extern "C" __declspec(dllexport)
#else
#define FORR_MODULE_EXPORT extern "C" __attribute__((visibility("default")))
#endif

// this define creates a function to be found by the 'ForrRuntime' or 'ForrEditor' via 'fe::dll_api::load_library()'
// use it as an entry point into your game/mod
//
// @param name name of the dll module
// @param is_primary defines is this a game or a mod for the game. primary dll modules are loaded first
// @param on_initialize a pointer to a function, which will be called on initialize. you can put 'nullptr' here
// @param on_update a pointer to a function, which will be called every frame. you can put 'nullptr' here
// @param on_release a pointer to a function, which will be called on release. you can put 'nullptr' here
//
// @returns the built application desc, which is going to be used by the executer : ForrRuntime or ForrEditor
#define FORR_REGISTER_DLL_MODULE(name, is_primary, on_initialize, on_update, on_release) \
    FORR_MODULE_EXPORT fe::dll_api::application_desc* create_application_desc() {        \
        static fe::dll_api::application_desc result{                                     \
            name,                                                                        \
            is_primary,                                                                  \
            on_initialize,                                                               \
            on_update,                                                                   \
            on_release,                                                                  \
        };                                                                               \
        return &result;                                                                  \
    }
