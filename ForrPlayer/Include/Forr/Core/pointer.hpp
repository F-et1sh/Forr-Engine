/*===============================================

    Forr Engine

    File : pointer.hpp
    Role : slot map

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <array>
#include <cstddef>
#include <concepts>
#include <functional>
#include <limits>
#include <new>
#include <tuple>
#include <utility>

#include "attributes.hpp"
#include "logging.hpp"

namespace fe {
    using default_handle_t     = uint32_t;
    using default_generation_t = uint32_t;
    using default_packed_t     = uint64_t;

    struct empty_metadata_t {};

    template <typename T>
    concept storable_t =
        !std::is_void_v<T> &&
        !std::is_reference_v<T> &&
        !std::is_const_v<T> &&
        !std::is_volatile_v<T> &&
        !std::is_array_v<T> &&
        !std::is_function_v<T> &&
        std::destructible<T>;

    // this is pointer concept without metadata
    template <typename T>
    concept base_pointer_t = requires(T t) {
        typename T::HandleType;
        typename T::GenerationType;
        typename T::MetadataType; // this must be here anyway

        { T{} };

        { t.index() } -> std::same_as<typename T::HandleType>;
        { t.generation() } -> std::same_as<typename T::GenerationType>;
    };

    // this includes metadata checking
    template <typename T>
    concept pointer_t = base_pointer_t<T> && // base
                        // without metadata
                        ((std::is_same_v<typename T::MetadataType, empty_metadata_t> &&
                          requires {
                              { T(std::declval<typename T::HandleType>(),
                                  std::declval<typename T::GenerationType>()) };
                          }) ||
                         // with metadata
                         requires(T t) {
                             { T(std::declval<typename T::HandleType>(),
                                 std::declval<typename T::GenerationType>(),
                                 std::declval<typename T::MetadataType>()) };

                             { t.metadata() } -> std::same_as<typename T::MetadataType&>;
                         });

    template <typename T>
    struct metadata_traits {
    private:
        template <typename C>
        static auto test(int) -> decltype(&C::operator(), std::true_type{});

        template <typename C>
        static auto test(...) -> std::false_type;

    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };

    template <typename T>
    concept metadata_t = std::same_as<T, empty_metadata_t> || metadata_traits<T>::value;

    template <typename T,
              typename HandleT,
              typename GenerationT,
              typename Metadata,
              typename PackedT>
    concept pointer_packer_t = requires(HandleT     index,
                                        GenerationT generation,
                                        Metadata    fields) {
        metadata_t<Metadata>;
        { T::operator()(index, generation, fields) } -> std::same_as<PackedT>;
    };

    template <typename T,
              typename HandleT,
              typename GenerationT,
              typename Metadata,
              typename PackedT>
    concept pointer_unpacker_t = requires(PackedT packed) {
        metadata_t<Metadata>;
        { T::operator()(packed) } -> std::same_as<std::tuple<HandleT, GenerationT, Metadata>>;
    };

    template <metadata_t Metadata>
    struct pointer_storage {
    public:
        constexpr pointer_storage() noexcept = default;
        constexpr explicit pointer_storage(Metadata metadata) noexcept
            : m_metadata(std::move(metadata)) {}

        FORR_NODISCARD constexpr Metadata&       metadata() noexcept { return m_metadata; }
        FORR_NODISCARD constexpr const Metadata& metadata() const noexcept { return m_metadata; }

        constexpr bool operator==(const pointer_storage&) const noexcept = default;

    protected:
        FORR_NODISCARD constexpr Metadata get_fields_or_empty() const noexcept { return m_metadata; }
        constexpr void                    set_fields_or_ignore(Metadata metadata) noexcept { m_metadata = std::move(metadata); }

    private:
        Metadata m_metadata{};
    };

    template <>
    struct pointer_storage<empty_metadata_t> {
    public:
        constexpr pointer_storage() noexcept = default;

        void metadata() const = delete;

        constexpr bool operator==(const pointer_storage&) const noexcept = default;

    protected:
        FORR_NODISCARD constexpr empty_metadata_t get_fields_or_empty() const noexcept { return {}; } // NOLINT(readability-convert-member-functions-to-static)
        constexpr void                            set_fields_or_ignore(empty_metadata_t) noexcept {}  //NOLINT(readability-named-parameter)
    };

    // TODO : write more comments here
    //
    // note that 'Metadata' aren't used to compare pointers ( handles ) - it is just metadata
    template <typename T,
              typename HandleT     = default_handle_t,
              typename GenerationT = default_generation_t,
              typename PackedT     = default_packed_t,
              metadata_t Metadata  = empty_metadata_t>
    class FORR_NODISCARD pointer : private pointer_storage<Metadata> {
    public:
        constexpr static PackedT PACKING_SHIFT = sizeof(GenerationT) * 8;

        static_assert(sizeof(HandleT) * 8 + sizeof(GenerationT) * 8 <= sizeof(PackedT) * 8,
                      "HandleT and GenerationT do not fit into PackedT");

        struct DefaultPacker {
        public:
            FORR_NODISCARD static constexpr PackedT operator()(HandleT index, GenerationT generation, Metadata metadata) noexcept {
                return (static_cast<PackedT>(index) << PACKING_SHIFT) | static_cast<PackedT>(generation);
            }
        };

        struct DefaultUnpacker {
        public:
            FORR_NODISCARD static constexpr std::tuple<HandleT, GenerationT, Metadata> operator()(PackedT packed) noexcept {
                return { static_cast<HandleT>(packed >> PACKING_SHIFT),
                         static_cast<GenerationT>(packed & std::numeric_limits<GenerationT>::max()),
                         Metadata{} };
            }
        };

        using HandleType     = HandleT;
        using GenerationType = GenerationT;
        using MetadataType   = Metadata;
        using Storage        = pointer_storage<Metadata>;
        using Storage::metadata;

    public:
        constexpr pointer(HandleT     index,
                          GenerationT generation,
                          Metadata    metadata) noexcept
            requires(!std::same_as<Metadata, empty_metadata_t>)
            : m_index(index), m_generation(generation), Storage(std::move(metadata)) {}

        constexpr pointer(HandleT index, GenerationT generation) noexcept
            : m_index(index), m_generation(generation) {}
        ~pointer() = default;

        template <typename UnpackFn = DefaultUnpacker>
            requires pointer_unpacker_t<UnpackFn, HandleT, GenerationT, Metadata, PackedT>
        constexpr explicit pointer(PackedT packed) noexcept {
            auto unpacked = UnpackFn::operator()(packed);

            m_index      = std::get<0>(unpacked);
            m_generation = std::get<1>(unpacked);
            this->set_fields_or_ignore(std::get<2>(unpacked));
        }

        constexpr pointer() noexcept                = default;
        pointer(const pointer&) noexcept            = default;
        pointer& operator=(const pointer&) noexcept = default;

        FORR_NODISCARD constexpr HandleT     index() const noexcept { return m_index; }
        FORR_NODISCARD constexpr GenerationT generation() const noexcept { return m_generation; }

        template <typename PackFn = DefaultPacker>
            requires pointer_packer_t<PackFn, HandleT, GenerationT, Metadata, PackedT>
        FORR_NODISCARD constexpr PackedT packed() const noexcept { return PackFn::operator()(m_index, m_generation, this->get_fields_or_empty()); }

        template <typename PackFn = DefaultPacker>
            requires pointer_packer_t<PackFn, HandleT, GenerationT, Metadata, PackedT>
        FORR_NODISCARD static constexpr PackedT packed(const pointer& pointer_to_pack) noexcept {
            return PackFn::operator()(pointer_to_pack.m_index,
                                      pointer_to_pack.m_generation,
                                      pointer_to_pack.get_fields_or_empty());
        }

        template <typename UnpackFn = DefaultUnpacker>
            requires pointer_unpacker_t<UnpackFn, HandleT, GenerationT, Metadata, PackedT>
        FORR_NODISCARD static constexpr pointer from_packed(PackedT packed) noexcept {
            const auto unpacked = UnpackFn::operator()(packed);

            pointer result{};
            result.m_index      = std::get<0>(unpacked);
            result.m_generation = std::get<1>(unpacked);
            result.set_fields_or_ignore(std::get<2>(unpacked));

            return result;
        }

        FORR_NODISCARD constexpr bool is_valid() const noexcept {
            return m_index != std::numeric_limits<HandleT>::max() &&
                   m_generation != std::numeric_limits<GenerationT>::max();
        }

        FORR_NODISCARD constexpr bool operator==(const pointer& other) const noexcept {
            if constexpr (!std::is_same_v<Metadata, empty_metadata_t>) {
                return m_index == other.m_index &&
                       m_generation == other.m_generation &&
                       static_cast<const Storage&>(*this) == static_cast<const Storage&>(other);
            }
            else {
                return m_index == other.m_index &&
                       m_generation == other.m_generation;
            }
        }
        FORR_NODISCARD constexpr bool operator!=(const pointer& other) const noexcept { return !(*this == other); }

        FORR_NODISCARD constexpr operator bool() const noexcept { return this->is_valid(); }

    private:
        HandleT     m_index{ std::numeric_limits<HandleT>::max() };
        GenerationT m_generation{ std::numeric_limits<GenerationT>::max() };
    };

    template <typename T,
              typename HandleT,
              typename GenerationT,
              typename PackedT,
              typename Metadata,
              typename PackFn   = pointer<T,
                                          HandleT,
                                          GenerationT,
                                          PackedT,
                                          Metadata>::DefaultPacker,
              typename UnpackFn = pointer<T,
                                          HandleT,
                                          GenerationT,
                                          PackedT,
                                          Metadata>::DefaultUnpacker>
    struct pointer_hash {
        constexpr std::size_t operator()(const pointer<T, HandleT, GenerationT, PackedT>& p) const noexcept {
            return std::hash<PackedT>{}(p.packed<PackFn>());
        }
    };

    // TODO : use generation '0' as invalid
    template <storable_t T, pointer_t PointerT = pointer<T>>
    class typed_pointer_storage {
    public:
        struct Slot {
        public:
            alignas(T) std::array<std::byte, sizeof(T)> storage{};
        };

        template <bool IsConst>
        struct Iterator {
            using iterator_concept  = std::forward_iterator_tag;
            using iterator_category = std::forward_iterator_tag;
            using difference_type   = std::ptrdiff_t;
            using value_type        = T;
            using pointer           = std::conditional_t<IsConst, const T*, T*>;
            using reference         = std::conditional_t<IsConst, const T&, T&>;

            using ContainerPtr = std::conditional_t<IsConst, const typed_pointer_storage<T, PointerT>*, typed_pointer_storage<T, PointerT>*>;
            using IndexType    = PointerT::HandleType;

            ContainerPtr container{ nullptr };
            IndexType    index{ 0 };

            constexpr void skip_dead() noexcept {
                if (!container) return;
                const auto size = static_cast<IndexType>(container->m_slots_alive.size());
                while (index < size && container->m_slots_alive[index] == 0) {
                    ++index;
                }
            }

            constexpr reference operator*() const noexcept {
                return *container->get_ptr(index);
            }

            constexpr pointer operator->() const noexcept {
                return container->get_ptr(index);
            }

            FORR_NODISCARD constexpr PointerT handle() const noexcept {
                return PointerT{ index, container->m_slots_generation[index] };
            }

            constexpr Iterator& operator++() noexcept {
                ++index;
                skip_dead();
                return *this;
            }

            constexpr Iterator operator++(int) noexcept {
                Iterator temp = *this;
                ++(*this);
                return temp;
            }

            constexpr Iterator& operator--() noexcept {
                --index;
                skip_dead();
                return *this;
            }

            constexpr Iterator operator--(int) noexcept {
                Iterator temp = *this;
                --(*this);
                return temp;
            }

            constexpr bool operator==(const Iterator& other) const noexcept {
                return container == other.container && index == other.index;
            }

            constexpr Iterator() noexcept = default;
            constexpr Iterator(ContainerPtr container, IndexType index) noexcept
                : container(container), index(index) { this->skip_dead(); }
        };

        using iterator               = Iterator<false>;
        using const_iterator         = Iterator<true>;
        using reverse_iterator       = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        FORR_NODISCARD constexpr iterator begin() noexcept {
            iterator it{ this, 0 };
            it.skip_dead();
            return it;
        }

        FORR_NODISCARD constexpr iterator end() noexcept {
            return iterator{ this, static_cast<PointerT::HandleType>(this->size()) };
        }

        FORR_NODISCARD constexpr const_iterator begin() const noexcept {
            const_iterator it{ this, 0 };
            it.skip_dead();
            return it;
        }

        FORR_NODISCARD constexpr const_iterator end() const noexcept {
            return const_iterator{ this, static_cast<PointerT::HandleType>(this->size()) };
        }

        FORR_NODISCARD constexpr reverse_iterator rbegin() noexcept {
            return reverse_iterator(this->end());
        }

        FORR_NODISCARD constexpr const_reverse_iterator rbegin() const noexcept {
            return const_reverse_iterator(this->end());
        }

        FORR_NODISCARD constexpr reverse_iterator rend() noexcept {
            return reverse_iterator(this->begin());
        }

        FORR_NODISCARD constexpr const_reverse_iterator rend() const noexcept {
            return const_reverse_iterator(this->begin());
        }

        FORR_NODISCARD constexpr const_iterator cbegin() const noexcept {
            return this->begin();
        }

        FORR_NODISCARD constexpr const_iterator cend() const noexcept {
            return this->end();
        }

        FORR_NODISCARD constexpr const_reverse_iterator crbegin() const noexcept {
            return this->rbegin();
        }

        FORR_NODISCARD constexpr const_reverse_iterator crend() const noexcept {
            return this->rend();
        }

    public:
        typed_pointer_storage() = default;
        ~typed_pointer_storage() { this->free(); }

        FORR_CLASS_NONCOPYABLE(typed_pointer_storage)

        typed_pointer_storage(typed_pointer_storage&& other) noexcept
            : m_slots_object(std::move(other.m_slots_object)),
              m_slots_generation(std::move(other.m_slots_generation)),
              m_slots_alive(std::move(other.m_slots_alive)),
              m_free_list(std::move(other.m_free_list)) {}

        typed_pointer_storage& operator=(typed_pointer_storage&& other) noexcept {
            if (this != &other) {
                this->free();

                m_slots_object     = std::move(other.m_slots_object);
                m_slots_generation = std::move(other.m_slots_generation);
                m_slots_alive      = std::move(other.m_slots_alive);
                m_free_list        = std::move(other.m_free_list);
            }
            return *this;
        }

        FORR_NODISCARD PointerT create(const T& value)
            requires std::is_same_v<typename PointerT::MetadataType, empty_metadata_t>
        {
            return emplace(value);
        }

        FORR_NODISCARD PointerT create(T&& value)
            requires std::is_same_v<typename PointerT::MetadataType, empty_metadata_t>
        {
            return emplace(std::move(value));
        }

        template <typename CustomFieldArgs>
            requires(!std::is_same_v<typename PointerT::MetadataType, empty_metadata_t>)
        FORR_NODISCARD PointerT create(const CustomFieldArgs& metadata_args, const T& value) {
            return emplace(metadata_args, value);
        }
        template <typename CustomFieldArgs>
            requires(!std::is_same_v<typename PointerT::MetadataType, empty_metadata_t>)
        FORR_NODISCARD PointerT create(const CustomFieldArgs& metadata_args, T&& value) {
            return emplace(metadata_args, std::move(value));
        }

        FORR_NODISCARD PointerT create()
            requires std::default_initializable<T>
        {
            return emplace();
        }

        template <typename... Args>
            requires std::is_same_v<typename PointerT::MetadataType, empty_metadata_t> && std::constructible_from<T, Args...>
        FORR_NODISCARD PointerT emplace(Args&&... args) {
            auto result = this->allocate_slot(std::forward<Args>(args)...);
            return PointerT(result.first, result.second);
        }

        template <typename... Args, typename CustomFieldArgs>
            requires(!std::is_same_v<typename PointerT::MetadataType, empty_metadata_t> && std::constructible_from<T, Args...>)
        FORR_NODISCARD PointerT emplace(const CustomFieldArgs& metadata_args, Args&&... args) {
            auto result = this->allocate_slot(std::forward<Args>(args)...);
            // if you're getting an error here and it's written "Cannot convert something...", then you most likely
            // forgot to pass your metadata arguments
            return PointerT(result.first, result.second, PointerT::MetadataType::operator()(metadata_args));
        }

        void destroy(PointerT handle) {
            //fe::logging::debug("destroying pointer %s :\n"
            //                   "pointer index : %llu\n"
            //                   "pointer generation : %llu",
            //                   typeid(PointerT).name(),
            //                   static_cast<uint64_t>(handle.index()),
            //                   static_cast<uint64_t>(handle.generation()));

            if (!is_valid(handle)) {
                fe::logging::warning("called 'fe::typed_pointer_storage<>::destroy()' with invalid handle.\n"
                                     "It is not an error yet, but better check your code, because this may cause terrible bugs.\n"
                                     "pointer index : %llu\n"
                                     "pointer generation : %llu",
                                     static_cast<uint64_t>(handle.index()),
                                     static_cast<uint64_t>(handle.generation()));
                return;
            }

            std::destroy_at(get_ptr(handle.index()));
            m_slots_alive[handle.index()] = false;
            m_free_list.emplace_back(handle.index());
        }

        FORR_NODISCARD T* get(PointerT handle) {
            if (!is_valid(handle)) return nullptr;
            return get_ptr(handle.index());
        }

        FORR_NODISCARD const T* get(PointerT handle) const {
            if (!is_valid(handle)) return nullptr;
            return get_ptr(handle.index());
        }

        FORR_NODISCARD bool is_valid(PointerT handle) const {
            if (handle.index() >= m_slots_alive.size()) return false;
            if (!m_slots_alive[handle.index()]) return false;
            return m_slots_generation[handle.index()] == handle.generation();
        }

        FORR_NODISCARD size_t size() const noexcept {
            return m_slots_alive.size() - m_free_list.size();
        }

        FORR_NODISCARD size_t allocated_slots() const noexcept {
            return m_slots_object.size();
        }

        FORR_NODISCARD size_t capacity() const noexcept {
            return m_slots_object.capacity();
        }

        // TODO : I'm not sure about this method, maybe needs to be rewritten
        void reserve(size_t new_capacity) {
            m_slots_object.reserve(new_capacity);
            m_slots_generation.reserve(new_capacity);
            m_slots_alive.reserve(new_capacity);
        }

        // this function doesn't free the memory, but only destroys all objects. if you need to free all memory use 'fe::typed_pointer_storage<>::free()'
        void clear() noexcept {
            for (size_t i = 0; i < m_slots_object.size(); i++) {
                // 'fe::typed_pointer_storage<>::destroy()' already checks that the pointer is valid,
                // but then it prints a warning message, because that function is commonly used by the user
                // so it's better to not pass invalid object into 'fe::typed_pointer_storage<>::destroy()'
                if (!m_slots_alive[i]) continue;

                PointerT ptr(i, m_slots_generation[i]);
                this->destroy(ptr);
            }
        }

        // this function calls 'fe::typed_pointer_storage<>::clear()' and frees the allocated memory
        void free() noexcept {
            this->clear();
            m_slots_object.clear();
            m_slots_generation.clear();
            m_slots_alive.clear();
            m_free_list.clear();
        }

        // this function runs your lambda through all objects of the storage
        // it can be invoked by :
        //
        // [](T&, fe::pointer<T>) -> void {}
        // [](fe::pointer<T>, T&) -> void {}
        // [](T&) -> void {}
        // []() -> void {}
        //
        // the same but with const ( in the second overload )
        // [](fe::pointer<T>) -> void {}
        // [](const T&, fe::pointer<T>) -> void {}
        // [](fe::pointer<T>, const T&) -> void {}
        // [](const T&) -> void {}
        //
        // and the same but with the current index - this index is
        // not the number of the object in the 'fe::typed_pointer_storage', but the
        // index of current iteration
        // [](T&, fe::pointer<T>, size_t) -> void {}
        // [](fe::pointer<T>, T&, size_t) -> void {}
        // [](T&, size_t) -> void {}
        // [](size_t) -> void {}
        //
        // [](fe::pointer<T>, size_t) -> void {}
        // [](const T&, fe::pointer<T>, size_t) -> void {}
        // [](fe::pointer<T>, const T&, size_t) -> void {}
        // [](const T&, size_t) -> void {}
        // [](size_t) -> void {}
        template <typename Func>
        void for_each(Func&& func) {
            // index to pass into the function
            size_t index{};

            for (size_t i = 0; i < m_slots_object.size(); i++) {
                if (!m_slots_alive[i]) continue;

                T&       object = *get_ptr(i);
                PointerT ptr(i, m_slots_generation[i]);

                // with index
                if constexpr (std::is_invocable_v<Func, T&, PointerT, size_t>) {
                    func(object, ptr, index);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, T&, size_t>) {
                    func(ptr, object, index);
                }
                else if constexpr (std::is_invocable_v<Func, T&, size_t>) {
                    func(object, index);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, size_t>) {
                    func(ptr, index);
                }
                else if constexpr (std::is_invocable_v<Func, size_t>) {
                    func(index);
                }
                // without index
                else if constexpr (std::is_invocable_v<Func, T&, PointerT>) {
                    func(object, ptr);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, T&>) {
                    func(ptr, object);
                }
                else if constexpr (std::is_invocable_v<Func, T&>) {
                    func(object);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT>) {
                    func(ptr);
                }
                else if constexpr (std::is_invocable_v<Func>) {
                    func();
                }
                else {
                    static_assert(false, "fe::typed_pointer_storage : for_each lambda has invalid signature");
                }

                index++;
            }
        }

        // this function runs your lambda through all objects of the storage
        // it can be invoked by :
        //
        // [](T&, fe::pointer<T>) -> void {}
        // [](fe::pointer<T>, T&) -> void {}
        // [](T&) -> void {}
        // []() -> void {}
        //
        // the same but with const ( in this overload )
        // [](fe::pointer<T>) -> void {}
        // [](const T&, fe::pointer<T>) -> void {}
        // [](fe::pointer<T>, const T&) -> void {}
        // [](const T&) -> void {}
        //
        // and the same but with the current index - this index is
        // not the number of the object in the 'fe::typed_pointer_storage', but the
        // index of current iteration
        // [](T&, fe::pointer<T>, size_t) -> void {}
        // [](fe::pointer<T>, T&, size_t) -> void {}
        // [](T&, size_t) -> void {}
        // [](size_t) -> void {}
        //
        // [](fe::pointer<T>, size_t) -> void {}
        // [](const T&, fe::pointer<T>, size_t) -> void {}
        // [](fe::pointer<T>, const T&, size_t) -> void {}
        // [](const T&, size_t) -> void {}
        // [](size_t) -> void {}
        template <typename Func>
        void for_each(Func&& func) const {
            // index to pass into the function
            size_t index{};

            for (size_t i = 0; i < m_slots_object.size(); i++) {
                if (!m_slots_alive[i]) continue;

                const T& object = *get_ptr(i);
                PointerT ptr(i, m_slots_generation[i]);

                // with index
                if constexpr (std::is_invocable_v<Func, const T&, PointerT, size_t>) {
                    func(object, ptr, index);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, const T&, size_t>) {
                    func(ptr, object, index);
                }
                else if constexpr (std::is_invocable_v<Func, const T&, size_t>) {
                    func(object, index);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, size_t>) {
                    func(ptr, index);
                }
                else if constexpr (std::is_invocable_v<Func, size_t>) {
                    func(index);
                }
                // without index
                else if constexpr (std::is_invocable_v<Func, const T&, PointerT>) {
                    func(object, ptr);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT, const T&>) {
                    func(ptr, object);
                }
                else if constexpr (std::is_invocable_v<Func, const T&>) {
                    func(object);
                }
                else if constexpr (std::is_invocable_v<Func, PointerT>) {
                    func(ptr);
                }
                else if constexpr (std::is_invocable_v<Func>) {
                    func();
                }
                else {
                    static_assert(false, "fe::typed_pointer_storage : const for_each lambda has invalid signature");
                }

                index++;
            }
        }

    private:
        FORR_NODISCARD T* get_ptr(size_t index) noexcept {
            return std::launder(reinterpret_cast<T*>(m_slots_object[index].storage.data()));
        }

        FORR_NODISCARD const T* get_ptr(size_t index) const noexcept {
            return std::launder(reinterpret_cast<const T*>(m_slots_object[index].storage.data()));
        }

        template <typename... Args>
        std::pair<typename PointerT::HandleType, typename PointerT::GenerationType> allocate_slot(Args&&... args) {
            typename PointerT::HandleType index{};

            if (!m_free_list.empty()) {
                index = m_free_list.back();

                try {
                    // if you're getting an error here, then most likely you are :
                    // - passing wrong arguments to the constructor ( Args&&... ) or wrong number of arguments; zero counts
                    // - forgot 'std::move()' for movable-only objects
                    std::construct_at(get_ptr(index), std::forward<Args>(args)...);
                    m_slots_alive[index] = true;
                }
                catch (...) {
                    m_slots_alive.pop_back();
                    m_slots_generation.pop_back();
                    m_slots_object.pop_back();

                    fe::logging::fatal("Failed to create an object in fe::typed_pointer_storage::emplace()");
                }
            }
            else {
                if (m_slots_generation.size() >= std::numeric_limits<typename PointerT::HandleType>::max()) {
                    fe::logging::fatal("Handle overflow");
                }

                index = static_cast<PointerT::HandleType>(m_slots_generation.size());

                m_slots_object.emplace_back();
                m_slots_generation.emplace_back(0);
                m_slots_alive.emplace_back(false);

                try {
                    // if you're getting an error here, then most likely you are :
                    // - passing wrong arguments to the constructor ( Args&&... ) or wrong number of arguments; zero counts
                    // - forgot 'std::move()' for movable-only objects
                    std::construct_at(get_ptr(index), std::forward<Args>(args)...);
                    m_slots_alive[index] = true;
                }
                catch (...) {
                    m_slots_alive.pop_back();
                    m_slots_generation.pop_back();
                    m_slots_object.pop_back();

                    fe::logging::fatal("Failed to create an object in fe::typed_pointer_storage::emplace()");
                }
            }

            return { index, m_slots_generation[index] };
        }

    private:
        // devided to be more cache friendly
        std::vector<Slot>                              m_slots_object;
        std::vector<typename PointerT::GenerationType> m_slots_generation;
        std::vector<uint8_t>                           m_slots_alive; // use 'uint8_t' instead of 'bool' for simple byte-addressable storage
        //

        std::vector<typename PointerT::HandleType> m_free_list;
    };

} // namespace fe

namespace std {
    template <typename T, typename HandleT, typename GenerationT, typename PackedT, typename Metadata>
    struct hash<fe::pointer<T, HandleT, GenerationT, PackedT, Metadata>> {
        constexpr std::size_t operator()(const fe::pointer<T, HandleT, GenerationT, PackedT, Metadata>& p) const noexcept {
            return std::hash<PackedT>{}(p.packed());
        }
    };
} // namespace std
