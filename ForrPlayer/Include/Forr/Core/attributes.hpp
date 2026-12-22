/*===============================================

    Forr Engine

    File : attributes.hpp
    Role : useful defines.
        Based on Godot. MIT License ( https://github.com/godotengine/godot )

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once

// versions
//
// C++98/C++03 --> 199711L
// C++11       --> 201103L
// C++14       --> 201402L
// C++17       --> 201703L
// C++20       --> 202002L
// C++23       --> 202302L
// C++26       --> 202603L

#if __cplusplus >= 201103L // C++11
#define FORR_STATIC static
#define FORR_CONSTEXPR constexpr
#define FORR_NORETURN [[noreturn]]
#else
#define FORR_STATIC
#define FORR_CONSTEXPR
#define FORR_NORETURN
#endif

#if __cplusplus >= 201402L // C++14
#define FORR_DEPRECATED [[deprecated]]
#else
#define FORR_DEPRECATED
#endif

#if __cplusplus >= 201703L // C++17
#define FORR_MAYBE_UNUSED [[maybe_unused]]
#define FORR_NODISCARD [[nodiscard]]
#define FORR_INLINE inline
#else
#define FORR_MAYBE_UNUSED
#define FORR_NODISCARD
#define FORR_INLINE
#endif

#if __cplusplus >= 201703L // C++17
#define FORR_MAYBE_UNUSED [[maybe_unused]]
#define FORR_NODISCARD [[nodiscard]]
#else
#define FORR_MAYBE_UNUSED
#define FORR_NODISCARD
#endif

#if __cplusplus >= 202002L // C++20
#define FORR_LIKELY [[likely]]
#define FORR_UNLIKELY [[unlikely]]
#define FORR_CONSTEVAL consteval
#define FORR_CONSTINIT constinit
#define FORR_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#else
#define FORR_LIKELY
#define FORR_UNLIKELY
#define FORR_CONSTEVAL
#define FORR_CONSTINIT
#define FORR_NO_UNIQUE_ADDRESS
#endif

#ifdef _WIN32
#ifdef FORRENGINE_EXPORTS
#define FORR_API __declspec(dllexport)
#else
#define FORR_API __declspec(dllimport)
#endif
#else
#define FORR_API
#endif

// Should always inline no matter what
#ifndef FORR_ALWAYS_INLINE
#ifdef __GNUC__
#define FORR_ALWAYS_INLINE __attribute__((always_inline)) inline
#elifdef _MSC_VER
#define FORR_ALWAYS_INLINE __forceinline
#else
#define FORR_ALWAYS_INLINE inline
#endif
#endif

// Should always inline, except in dev builds because it makes debugging harder,
// or `size_enabled` builds where inlining is actively avoided
#ifndef FORR_FORCE_INLINE
#if defined(_DEBUG) || defined(SIZE_EXTRA)
#define FORR_FORCE_INLINE inline
#else
#define FORR_FORCE_INLINE FORR_ALWAYS_INLINE
#endif
#endif

// Should never inline
#ifndef FORR_NO_INLINE
#ifdef __GNUC__
#define FORR_NO_INLINE __attribute__((noinline))
#elifdef _MSC_VER
#define FORR_NO_INLINE __declspec(noinline)
#else
#define FORR_NO_INLINE
#endif
#endif

// Windows badly defines a lot of stuff we'll never use. Undefine it.
#ifdef _WIN32
#undef min        // override standard definition
#undef max        // override standard definition
#undef ERROR      // override ( really stupid ) wingdi.h standard definition
#undef DELETE     // override ( another really stupid ) winnt.h standard definition
#undef MessageBox // override winuser.h standard definition
#undef Error
#undef OK
#undef CONNECT_DEFERRED // override from Windows SDK, clashes with Object enum
#undef MONO_FONT
#endif

#define FORR_CLASS_COPYABLE(T)                                                 \
    T(const T&)            = default; /* NOLINT(bugprone-macro-parentheses) */ \
    T& operator=(const T&) = default; /* NOLINT(bugprone-macro-parentheses) */

#define FORR_CLASS_NONCOPYABLE(T)                                             \
    T(const T&)            = delete; /* NOLINT(bugprone-macro-parentheses) */ \
    T& operator=(const T&) = delete; /* NOLINT(bugprone-macro-parentheses) */

#define FORR_CLASS_MOVABLE(T)                                                      \
    T(T&&) noexcept            = default; /* NOLINT(bugprone-macro-parentheses) */ \
    T& operator=(T&&) noexcept = default; /* NOLINT(bugprone-macro-parentheses) */

#define FORR_CLASS_NONMOVABLE(T)                                                  \
    T(T&&) noexcept            = delete; /* NOLINT(bugprone-macro-parentheses) */ \
    T& operator=(T&&) noexcept = delete; /* NOLINT(bugprone-macro-parentheses) */

#define FORR_CLASS_MOVABLEONLY(T) \
    FORR_CLASS_NONCOPYABLE(T)     \
    FORR_CLASS_MOVABLE(T)
