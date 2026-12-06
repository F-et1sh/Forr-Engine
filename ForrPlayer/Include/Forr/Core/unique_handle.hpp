/*===============================================

    Forr Engine

    File : unique_handle.hpp
    Role : unified class to create RAII handles and/or scoped subscriptions

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <tuple>
#include <vector>
#include <functional>
#include <ranges>
#include <memory>

#include "attributes.hpp"

namespace fe {
    // TODO : wirte comments and provide 'InvalidT'. '0' is normal handle right now
    template <typename DestroyFn, typename... Handles>
    class unique_handle {
    public:
        static constexpr std::size_t HANDLES_COUNT = sizeof...(Handles);

    public:
        unique_handle() = default;
        explicit unique_handle(Handles... handles) noexcept
            : m_handles(handles...) {}

        ~unique_handle() { this->free(); }

        FORR_CLASS_NONCOPYABLE(unique_handle)

        unique_handle(unique_handle&& other) noexcept
            : m_handles(std::move(other.m_handles)) {
            other.reset_handles();
        }

        unique_handle& operator=(unique_handle&& other) noexcept {
            if (this != &other) {
                this->free();
                m_handles = std::move(other.m_handles);
                other.reset_handles(); // NOT other.free()
            }
            return *this;
        }

        void free() noexcept {
            std::apply(DestroyFn{}, m_handles);
            this->reset_handles();
        }

        void attach(Handles... handles) noexcept {
            std::tuple<Handles...> new_handles{ handles... };

            if (m_handles != new_handles) {
                this->free();
                m_handles = std::move(new_handles);
            }
        }

        auto get() const noexcept { return get_target_handle(); }

        operator auto() const noexcept { return get_target_handle(); }

        template <typename T>
        auto get() const noexcept { return std::get<T>(m_handles); }

    private:
        void reset_handles() noexcept {
            m_handles = std::tuple<Handles...>{ Handles{}... };
        }

        auto get_target_handle() const noexcept {
            return std::get<HANDLES_COUNT - 1>(m_handles);
        }

    private:
        std::tuple<Handles...> m_handles{ Handles{}... };
    };

    namespace detail {
        template <typename ClassType, typename... Args>
        struct unique_handle_traits_fn_base {
            using handle_type = unique_handle<ClassType, Args...>;
        };

        template <typename T>
        struct unique_handle_traits_fn;

        template <typename ClassType, typename ReturnType, typename... Args>
        struct unique_handle_traits_fn<ReturnType (ClassType::*)(Args...) const noexcept> : unique_handle_traits_fn_base<ClassType, Args...> {};

        template <typename ClassType, typename ReturnType, typename... Args>
        struct unique_handle_traits_fn<ReturnType (ClassType::*)(Args...) const> : unique_handle_traits_fn_base<ClassType, Args...> {};
    } // namespace detail

    // TODO : use 'static operator()' when IntelliSense will be able to parse it
    //
    // If you get error C2938 - 'fe::create_unique_handle' : Failed to specialize alias template :
    // destroy structure's operator() must have the same signature as in 'ReturnType (ClassType::*)(Args...) const noexcept' or 'ReturnType (ClassType::*)(Args...) const'
    // don't forget to put 'const noexcept' or just 'const'
    template <typename DestroyFn>
    using create_unique_handle = detail::unique_handle_traits_fn<decltype(&DestroyFn::operator())>::handle_type;

    // @brief this class tracks the lifetime of your move-only RAII handles;
    // you can use it to not create a field for every RAII handle you have to track
    class lifetime_tracker {
    public:
        lifetime_tracker() = default;
        ~lifetime_tracker() { this->free(); }

        FORR_CLASS_NONCOPYABLE(lifetime_tracker)

        lifetime_tracker(lifetime_tracker&& other) noexcept
            : m_cleanup(std::move(other.m_cleanup)) {}

        lifetime_tracker& operator=(lifetime_tracker&& other) noexcept {
            if (this != &other) {
                this->free();

                m_cleanup = std::move(other.m_cleanup);
            }
            return *this;
        }

        // @brief takes ownership of a move-only RAII handle and tracks its lifetime;
        // this function moves your scoped handle ( created via 'fe::create_unique_handle' ) and tracks its lifetime;
        //
        // @tparam HandleT a move-only handle type, usually created via 'fe::create_unique_handle'
        //
        // @param handle the RAII handle to take ownership of
        //
        // @returns lvalue reference of the stored handle
        template <typename HandleT>
            requires(!std::is_lvalue_reference_v<HandleT>)
        HandleT& track(HandleT&& handle) {
            auto     ptr = std::make_unique<HandleT>(std::forward<HandleT>(handle));
            HandleT& ref = *ptr;
            m_cleanup.emplace_back([p = std::move(ptr)]() {});
            return ref;
        }

        // @brief call a lambda on 'lifetime_tracker::free()' or in the destructor
        template <typename Fn>
        void call_on_free(Fn&& fn) {
            m_cleanup.emplace_back(std::forward<Fn>(fn));
        }

        // @brief call every lambda added by the 'lifetime_tracker::call_on_free()' and free every tracked handle; everything in reversed order
        void free() {
            for (auto& fn : std::views::reverse(m_cleanup)) {
                fn();
            }
            m_cleanup.clear();
        }

    private:
        std::vector<std::move_only_function<void()>> m_cleanup{};
    };

} // namespace fe
