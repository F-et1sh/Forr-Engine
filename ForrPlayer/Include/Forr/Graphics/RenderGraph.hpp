/*===============================================

    Forr Engine

    File : RenderGraph.hpp
    Role : render graph, interface for render passes and other helpers

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once

#include <type_traits>
#include <memory>

#include "Forr/Core/unique_handle.hpp"

#include "Forr/ResourceManagement/ResourceManager.hpp"
#include "RenderGraphTypes.hpp"

#include "entt/entt.hpp"

namespace fe {
    class IRenderer; // forward declaration

    // this structure is needed to collect only necessary components ( for example, MeshComponent ),
    //  ignoring others. And after collecting them, continue ECS calculation for frame N+1, while renderer
    //  is working on frame N
    template <typename... Components>
    struct RenderGraphCollector {
    private:
        entt::registry render_registry{};

    public:
        RenderGraphCollector(const entt::registry& source_registry) {
            this->Update(source_registry);
        }
        RenderGraphCollector()  = default;
        ~RenderGraphCollector() = default;

        FORR_CLASS_MOVABLEONLY(RenderGraphCollector)

        void Update(const entt::registry& source_registry) {
            this->Clear();
            (copyComponentPool<Components>(source_registry), ...);
        }

        void Clear() {
            render_registry.clear();
        }

        const entt::registry& getRegistry() const { return render_registry; }
        entt::registry&       getRegistry() { return render_registry; }

    private:
        template <typename T>
        void copyComponentPool(const entt::registry& source_registry) {
            auto source_storage = source_registry.storage<T>();
            if (!source_storage || source_storage->empty()) {
                return;
            }

            auto& dst_storage = render_registry.storage<T>();
            dst_storage.reserve(source_storage->size());

            for (const auto& [entity, component] : source_storage->each()) {
                if (!render_registry.valid(entity)) {
                    std::ignore = render_registry.create(entity);
                }
                dst_storage.emplace(entity, component);
            }
        }
    };

    // a proxy to gather render commands from render pass
    struct RenderGraphContext {
        render_graph::CommandList command_list{};
        const entt::registry&     render_registry{}; // TODO : provide logic with this or remove

        RenderGraphContext& BindBuffer(const render_graph::BindBuffer& command) {
            command_list.enqueue(command);
            return *this;
        }

        RenderGraphContext& BindBuffer(graphics::ParameterHandle parameter_id) {
            return this->BindBuffer(render_graph::BindBuffer{ parameter_id });
        }

        RenderGraphContext& WriteBuffer(const render_graph::WriteBuffer& command) {
            command_list.enqueue(command);
            return *this;
        }

        RenderGraphContext& WriteBuffer(graphics::ParameterHandle parameter_id, std::span<const std::byte> data) {
            return this->WriteBuffer(render_graph::WriteBuffer{ parameter_id, data });
        }

        template <typename T>
        RenderGraphContext& WriteBuffer(graphics::ParameterHandle parameter_id, std::span<const T> data) {
            return this->WriteBuffer(render_graph::WriteBuffer{ parameter_id, std::as_bytes(data) });
        }

        template <typename R>
            requires std::ranges::contiguous_range<R>
        RenderGraphContext& WriteBuffer(graphics::ParameterHandle parameter_id, const R& range) {
            return this->WriteBuffer(parameter_id, std::span{ range });
        }

        RenderGraphContext& BindPipeline(const render_graph::BindPipeline& command) {
            command_list.enqueue(command);
            return *this;
        }

        RenderGraphContext& BindPipeline(const graphics::PipelineHandle& pipeline_handle) {
            command_list.enqueue(render_graph::BindPipeline{ pipeline_handle });
            return *this;
        }

        // temp
        RenderGraphContext& DrawModel(fe::pointer<resource::Model> model_ptr, uint32_t first_instance) {
            command_list.enqueue(render_graph::DrawModel{ model_ptr, first_instance });
            return *this;
        }

        // temp
        RenderGraphContext& DrawModel(const render_graph::DrawModel& command) {
            command_list.enqueue(command);
            return *this;
        }

        RenderGraphContext& DrawIndexed(const render_graph::DrawIndexed& command) {
            command_list.enqueue(command);
            return *this;
        }

        template <typename Command>
        RenderGraphContext& AddCommand(const Command& command) {
            command_list.enqueue(command);
            return *this;
        }

        RenderGraphContext(const entt::registry& render_registry) : render_registry(render_registry) {}
        ~RenderGraphContext() = default;

        FORR_CLASS_MOVABLE(RenderGraphContext)
        FORR_CLASS_NONCOPYABLE(RenderGraphContext)
    };

    // a proxy to gather setup commands from render pass
    struct RenderGraphBuilder {
        ResourceManager& resource_manager;
        IRenderer&       renderer;

        std::vector<render_graph::ImageBarrier> image_reads{};
        std::vector<render_graph::ImageBarrier> image_writes{};

        std::vector<render_graph::BufferBarrier> buffer_reads{};
        std::vector<render_graph::BufferBarrier> buffer_writes{};

        std::vector<render_graph::ImageDesc>  image_create_requests{};
        std::vector<render_graph::BufferDesc> buffer_create_requests{};

        std::vector<std::string> warnings{};
        std::vector<std::string> errors{};
        std::vector<std::string> fatals{};

        bool is_writes_to_screen{}; // TODO : this should work other way

        // TODO : this should work other way
        RenderGraphBuilder& writeToScreen(bool is_writes_to_screen) noexcept {
            this->is_writes_to_screen = is_writes_to_screen;
            return *this;
        }

        enum class ParameterCreationErrors {
            // TODO : provide this logic or rewrite
        };

        std::expected<graphics::ParameterHandle, ParameterCreationErrors> createParameter();

        // this render pass will still be in render graph without changes
        RenderGraphBuilder& assertWarning(const std::string& message) {
            warnings.emplace_back(message);
            return *this;
        }

        // this render pass will still be in render graph without changes
        RenderGraphBuilder& assertError(const std::string& message) {
            errors.emplace_back(message);
            return *this;
        }

        // this render pass will be removed from render graph after compiling
        RenderGraphBuilder& assertFatal(const std::string& message) {
            fatals.emplace_back(message);
            return *this;
        }

        RenderGraphBuilder& createImage(const render_graph::ImageDesc& desc) {
            image_create_requests.emplace_back(desc);
            return *this;
        }

        RenderGraphBuilder& createBuffer(const render_graph::BufferDesc& desc) {
            buffer_create_requests.emplace_back(desc);
            return *this;
        }

        RenderGraphBuilder& readImage(fe::string_hash hash, ResourceState to_state) {
            switch (to_state) {
                case ResourceState::RENDER_TARGET:
                case ResourceState::DEPTH_WRITE:
                case ResourceState::UNORDERED_ACCESS:
                case ResourceState::COPY_DST:
                case ResourceState::VERTEX_BUFFER:
                case ResourceState::INDEX_BUFFER:
                case ResourceState::CONSTANT_BUFFER:
                case ResourceState::INDIRECT_ARGUMENT:
                    fe::logging::error("RenderGraphBuilder::readImage() : wrong state %i", to_state);
                    return *this;
                    break;
            }
            image_reads.emplace_back(render_graph::ImageBarrier{ hash, ResourceState::UNDEFINED, to_state });
            return *this;
        }

        RenderGraphBuilder& writeImage(fe::string_hash hash, ResourceState to_state) {
            switch (to_state) {
                case ResourceState::DEPTH_READ:
                case ResourceState::SHADER_READ_ONLY:
                case ResourceState::COPY_SRC:
                case ResourceState::VERTEX_BUFFER:
                case ResourceState::INDEX_BUFFER:
                case ResourceState::CONSTANT_BUFFER:
                case ResourceState::INDIRECT_ARGUMENT:
                    fe::logging::error("RenderGraphBuilder::writeImage() : wrong state %i", to_state);
                    return *this;
                    break;
            }
            image_writes.emplace_back(render_graph::ImageBarrier{ hash, ResourceState::UNDEFINED, to_state });
            return *this;
        }

        RenderGraphBuilder(ResourceManager& resource_manager, IRenderer& renderer)
            : resource_manager(resource_manager), renderer(renderer) {}
        ~RenderGraphBuilder() = default;

        FORR_CLASS_MOVABLE(RenderGraphBuilder)
        FORR_CLASS_NONCOPYABLE(RenderGraphBuilder)
    };

    // this structure is needed for the 'fe::RenderGraph::Compile()'
    //  it is used by the renderer to create all resources
    struct RenderGraphCompileResult {
        std::vector<render_graph::ImageDesc>  image_descs{};
        std::vector<render_graph::BufferDesc> buffer_descs{};

        RenderGraphCompileResult()  = default;
        ~RenderGraphCompileResult() = default;

        FORR_CLASS_MOVABLE(RenderGraphCompileResult)
        FORR_CLASS_NONCOPYABLE(RenderGraphCompileResult)
    };

    // this structure is needed for the 'fe::RenderGraph::SetupResourceBindings()'
    struct RenderGraphBindings {
        std::unordered_map<size_t, graphics::TextureHandle> image_bindings{};
        std::unordered_map<size_t, graphics::BufferHandle>  buffer_bindings{};

        RenderGraphBindings()  = default;
        ~RenderGraphBindings() = default;

        FORR_CLASS_MOVABLE(RenderGraphBindings)
        FORR_CLASS_NONCOPYABLE(RenderGraphBindings)
    };

    struct EmptyRenderPassDataT {};

    // Context here is 'fe::RenderGraphBuilder' or 'fe::RenderGraphContext'
    template <typename Context, typename... Args>
    struct ExtractRenderPassDataTypeTraits {
        using RenderPassDataT = std::tuple_element_t<1, std::tuple<Args...>>;
    };

    // Context here is 'fe::RenderGraphBuilder' or 'fe::RenderGraphContext'
    template <typename Context, typename FirstArg>
    struct ExtractRenderPassDataTypeTraits<Context, FirstArg> { // partial specialization instead of 'std::conditional_t' to not get the 'tuple index out of bounds' error
        using RenderPassDataT = EmptyRenderPassDataT;
    };

    template <typename T>
    struct RenderPassFnTraits;

    template <typename ReturnType, typename... Args>
    struct RenderPassFnTraits<ReturnType (*)(Args...)> {
        using RenderPassDataT_Setup   = ExtractRenderPassDataTypeTraits<RenderGraphBuilder, std::decay_t<Args>...>::RenderPassDataT;
        using RenderPassDataT_Execute = ExtractRenderPassDataTypeTraits<RenderGraphContext, std::decay_t<Args>...>::RenderPassDataT;

        static_assert((sizeof...(Args) == 1) || (sizeof...(Args) == 2), "Wrong number of arguments");
    };

    template <typename RenderPassT>
    struct RenderPassTraits {
    private:
        using RenderPassDataT_Setup   = RenderPassFnTraits<decltype(&RenderPassT::Setup)>::RenderPassDataT_Setup;
        using RenderPassDataT_Execute = RenderPassFnTraits<decltype(&RenderPassT::Execute)>::RenderPassDataT_Execute;

        static_assert(std::is_same_v<RenderPassDataT_Setup, RenderPassDataT_Execute>, "RenderPassT::Setup() and RenderPassT::Execute() accept different data types");

    public:
        using RenderPassDataT = RenderPassDataT_Setup;
    };

    template <typename T>
    concept RenderPassConcept = requires(RenderGraphBuilder&                   builder,
                                         RenderGraphContext&                   context,
                                         RenderPassTraits<T>::RenderPassDataT& render_pass_data) {
        { T::Setup(builder, render_pass_data) } -> std::same_as<void>;
        { T::Execute(context, render_pass_data) } -> std::same_as<void>;
    } || requires(RenderGraphBuilder& builder, RenderGraphContext& context) {
        { T::Setup(builder) } -> std::same_as<void>;
        { T::Execute(context) } -> std::same_as<void>;
    };

    struct RenderPass {
        using SetupFunction   = void (*)(RenderGraphBuilder& builder, void*);
        using ExecuteFunction = void (*)(RenderGraphContext& context, void*);
        using DestroyFunction = void (*)(void*);

        fe::fixed_string<32> name{};
        void*                mapped_data{};

        SetupFunction   setup_function{};
        ExecuteFunction execute_function{};
        DestroyFunction destroy_function{};

        render_graph::BeginRenderPass compiled_begin_command{};
        render_graph::EndRenderPass   compiled_end_command{};

        std::vector<render_graph::ImageBarrier>  compiled_image_barriers{};
        std::vector<render_graph::BufferBarrier> compiled_buffer_barriers{};

        RenderPass() = default;
        ~RenderPass() {
            this->destroy();
        }

        FORR_CLASS_NONCOPYABLE(RenderPass)

        RenderPass(RenderPass&& other) noexcept
            : name(std::move(other.name)),
              mapped_data(std::exchange(other.mapped_data, nullptr)),
              setup_function(std::exchange(other.setup_function, nullptr)),
              execute_function(std::exchange(other.execute_function, nullptr)),
              destroy_function(std::exchange(other.destroy_function, nullptr)),
              compiled_begin_command(std::move(other.compiled_begin_command)),
              compiled_end_command(std::move(other.compiled_end_command)),
              compiled_image_barriers(std::move(other.compiled_image_barriers)),
              compiled_buffer_barriers(std::move(other.compiled_buffer_barriers)) {}

        RenderPass& operator=(RenderPass&& other) noexcept {
            if (this != &other) {
                this->destroy();

                name                     = std::move(other.name);
                mapped_data              = std::exchange(other.mapped_data, nullptr);
                setup_function           = std::exchange(other.setup_function, nullptr);
                execute_function         = std::exchange(other.execute_function, nullptr);
                destroy_function         = std::exchange(other.destroy_function, nullptr);
                compiled_begin_command   = std::move(other.compiled_begin_command);
                compiled_end_command     = std::move(other.compiled_end_command);
                compiled_image_barriers  = std::move(other.compiled_image_barriers);
                compiled_buffer_barriers = std::move(other.compiled_buffer_barriers);
            }
            return *this;
        }

    private:
        void destroy() {
            if (destroy_function && mapped_data) {
                destroy_function(mapped_data);
            }
            destroy_function = nullptr;
            mapped_data      = nullptr;
        }
    };

    /* forward declarations */
    class RenderGraph;
    template <RenderPassConcept RenderPassT>
    struct RenderPassHandle;

    template <typename T>
    struct RenderPassDestroy {
        void operator()(RenderGraph* render_graph, RenderPassHandle<T> render_pass_handle) const;
    };

    template <typename T>
    using ScopedRenderPassHandle = fe::create_unique_handle<RenderPassDestroy<T>>;

    // this is the structure you get in 'fe::RenderGraph::AddPass<>' to
    //  access your mapped data and to remove the render pass if needed
    template <RenderPassConcept RenderPassT>
    struct RenderPassHandle {
        using RenderPassDataT = RenderPassTraits<RenderPassT>::RenderPassDataT;

        RenderPassDataT*        mapped_data{};
        fe::pointer<RenderPass> render_pass_ptr{};
        fe::hashed_string_view  render_pass_name{};
        RenderGraph*            render_graph{};

        ScopedRenderPassHandle<RenderPassT> make_scoped() const {
            return ScopedRenderPassHandle<RenderPassT>{ render_graph, *this };
        }
    };

    class FORR_API RenderGraph {
    public:
        // this structure is used to access resources in a map
        // different versions of the same resource cannot be accessed
        struct ResourceHandle {
            fe::string_hash hashed_name{};
            uint32_t        version{};

            ResourceHandle() = default;
            ResourceHandle(fe::string_hash hashed_name, uint32_t version) : hashed_name(hashed_name), version(version) {}

            bool operator==(const ResourceHandle& other) const noexcept = default;
        };

        // this structure is used to hold version and the previous state of the resource
        struct Resource {
            uint32_t      version{};
            ResourceState old_state{ ResourceState::UNDEFINED };

            Resource() = default;
            Resource(uint32_t version, ResourceState old_state) : version(version), old_state(old_state) {}

            bool operator==(const Resource& other) const noexcept = default;
        };

        struct ResourceLifetime {
            uint32_t first_pass_index = std::numeric_limits<uint32_t>::max();
            uint32_t last_pass_index  = 0;

            ResourceLifetime() = default;
            ResourceLifetime(uint32_t first_pass_index, uint32_t last_pass_index)
                : first_pass_index(first_pass_index), last_pass_index(last_pass_index) {}

            bool operator==(const ResourceLifetime& other) const noexcept = default;
        };

        struct CompiledRenderPass { // a node for sorting algorithm
            struct ResourceBarrier {
                ResourceHandle handle{};
                ResourceState  old_state{};
                ResourceState  new_state{};

                ResourceBarrier() = default;
                ResourceBarrier(const ResourceHandle& handle, ResourceState old_state, ResourceState new_state)
                    : handle(handle), old_state(old_state), new_state(new_state) {}
            };

            fe::fixed_string<32> name{};

            std::vector<ResourceBarrier> image_reads{};
            std::vector<ResourceBarrier> image_writes{};

            std::vector<ResourceBarrier> buffer_reads{};
            std::vector<ResourceBarrier> buffer_writes{};

            std::vector<render_graph::ImageDesc>  image_create_requests{};
            std::vector<render_graph::BufferDesc> buffer_create_requests{};

            bool is_writes_to_screen{};

            CompiledRenderPass() = default;
            CompiledRenderPass(std::string_view                      name,
                               std::vector<ResourceBarrier>          image_reads,
                               std::vector<ResourceBarrier>          image_writes,
                               std::vector<ResourceBarrier>          buffer_reads,
                               std::vector<ResourceBarrier>          buffer_writes,
                               std::vector<render_graph::ImageDesc>  image_create_requests,
                               std::vector<render_graph::BufferDesc> buffer_create_requests,
                               bool                                  is_writes_to_screen)
                : name(name),
                  image_reads(std::move(image_reads)),
                  image_writes(std::move(image_writes)),
                  buffer_reads(std::move(buffer_reads)),
                  buffer_writes(std::move(buffer_writes)),
                  image_create_requests(std::move(image_create_requests)),
                  buffer_create_requests(std::move(buffer_create_requests)),
                  is_writes_to_screen(is_writes_to_screen) {}

            FORR_CLASS_MOVABLEONLY(CompiledRenderPass)
        };

    public:
        RenderGraph(ResourceManager& resource_manager, IRenderer& renderer) : m_ResourceManager(resource_manager), m_Renderer(renderer) {}
        ~RenderGraph() { this->Clear(); }

        FORR_CLASS_MOVABLEONLY(RenderGraph)

        template <RenderPassConcept RenderPassT, typename... RenderPassDataArgs>
        FORR_NODISCARD RenderPassHandle<RenderPassT> AddPass(fe::fixed_string_view<32> name, RenderPassDataArgs&&... render_pass_data_args) {
            using RenderPassDataT = RenderPassTraits<RenderPassT>::RenderPassDataT;

            RenderPass render_pass{};
            render_pass.name = name;

            auto it = std::ranges::find_if(m_RenderPasses, [&name](const RenderPass& e) -> bool {
                return e.name == name;
            });

            if (it != m_RenderPasses.end()) {
                render_pass.name = std::string{ std::string(render_pass.name) + "_" + std::to_string(m_RenderPasses.size()) };
                fe::logging::warning("Render passes' names must be unique. Changing \"%s\" to \"%s\"",
                                     name.c_str(),
                                     render_pass.name.c_str());
            }

            RenderPassHandle<RenderPassT> render_pass_handle{};
            render_pass_handle.render_pass_name = render_pass.name;

            if constexpr (!std::is_same_v<RenderPassDataT, EmptyRenderPassDataT>) {
                std::byte*       mapped_data_raw = m_RenderPassesData.allocate(sizeof(std::decay_t<RenderPassDataT>), alignof(RenderPassDataT));
                RenderPassDataT* mapped_data     = std::construct_at(reinterpret_cast<RenderPassDataT*>(mapped_data_raw), std::forward<RenderPassDataArgs>(render_pass_data_args)...);

                render_pass.mapped_data        = mapped_data;
                render_pass_handle.mapped_data = mapped_data;

                render_pass.setup_function   = [](RenderGraphBuilder& builder, void* render_pass_data) { RenderPassT::Setup(builder, *reinterpret_cast<RenderPassDataT*>(render_pass_data)); };
                render_pass.execute_function = [](RenderGraphContext& context, void* render_pass_data) { RenderPassT::Execute(context, *reinterpret_cast<RenderPassDataT*>(render_pass_data)); };
                render_pass.destroy_function = [](void* render_pass_data) { std::destroy_at(reinterpret_cast<RenderPassDataT*>(render_pass_data)); };
            }
            else {
                render_pass.mapped_data        = nullptr;
                render_pass_handle.mapped_data = nullptr;

                render_pass.setup_function   = [](RenderGraphBuilder& builder, void* render_pass_data) { RenderPassT::Setup(builder); };
                render_pass.execute_function = [](RenderGraphContext& context, void* render_pass_data) { RenderPassT::Execute(context); };
                render_pass.destroy_function = [](void* render_pass_data) {};
            }

            render_pass_handle.render_pass_ptr = m_RenderPasses.create(std::move(render_pass));
            render_pass_handle.render_graph    = this;

            return render_pass_handle;
        }

        template <RenderPassConcept RenderPassT>
        void RemovePass(RenderPassHandle<RenderPassT> render_pass_handle) {
            m_RenderPasses.destroy(render_pass_handle.render_pass_ptr);
            auto it = std::ranges::find(m_HandleQueue, render_pass_handle.render_pass_ptr);
            if (it != m_HandleQueue.end()) {
                m_HandleQueue.erase(it);
            }
        }

        void RemovePass(fe::pointer<RenderPass> render_pass_ptr) {
            m_RenderPasses.destroy(render_pass_ptr);
            auto it = std::ranges::find(m_HandleQueue, render_pass_ptr);
            if (it != m_HandleQueue.end()) {
                m_HandleQueue.erase(it);
            }
        }

        // @brief put this 'RenderGraphCompileResult' into the 'fe::IRenderer::CreateRenderGraphResources()',
        // then look at 'fe::RenderGraph::SetupResourceBindings()' description
        FORR_NODISCARD RenderGraphCompileResult Compile();
        // @brief after 'fe::RenderGraph::Compile()' you get 'fe::RenderGraphCompileResult' - you have to pass it into the renderer
        //  renderer should get you 'fe::RenderGraphBindings' to use it here;
        // basically, this function changes 'fe::RenderPass::compiled_image_barriers->hashed_name' to 'fe::RenderPass::compiled_image_barriers->texture_index'
        //  and the same for 'fe::RenderPass::compiled_buffer_barriers'
        void SetupResourceBindings(const RenderGraphBindings& bindings);

        FORR_NODISCARD render_graph::CommandList Execute(const entt::registry& render_data);

        void Clear();

    private:
        // @brief run Setup() for every added render pass and collect its required resources via fe::RenderGraphBuilder
        void collectRenderPasses(std::vector<CompiledRenderPass>& render_passes_dst, std::unordered_map<fe::string_hash, Resource>& resources_map);

        // @brief run Kahn's algorithm
        void sortRenderPasses(std::vector<CompiledRenderPass>& render_passes_dst);

        // @brief run culling : remove unused render passes
        void removeUnusedRenderPasses(std::vector<CompiledRenderPass>& render_passes_dst, std::unordered_map<fe::string_hash, Resource>& resources_map);

        // @brief translate 'fe::RenderGraph::CompiledRenderPass' to 'fe::RenderPass' and setup 'fe::RenderPass::compiled_image_barriers' and 'fe::RenderPass::compiled_buffer_barriers'
        void translateRenderPasses(std::vector<CompiledRenderPass>&               render_passes,
                                   std::unordered_map<fe::string_hash, Resource>& resources_map_dst);

        // @brief setup resource lifetimes
        void calculateResourceLifetimes(std::unordered_map<fe::string_hash, ResourceLifetime>& resource_lifetimes);

        // @brief set virutal indices in barriers
        // and prepare virtual indices for craetion commands to translate them into real indices later
        template <typename AcquireFn, typename ReleaseFn>
        void setupVirtualIndices(AcquireFn&&                                                         acquire_func,
                                 ReleaseFn&&                                                         release_func,
                                 std::unordered_map<fe::string_hash, ResourceLifetime>&              resource_lifetimes,
                                 std::unordered_map<fe::string_hash, render_graph::CreationCommand>& hashed_to_desc_map,
                                 std::unordered_map<fe::string_hash, size_t>&                        hashed_to_virtual_map_dst) {

            m_RenderPasses.for_each([&](RenderPass& render_pass, size_t i) {
                for (const auto& [hashed_name, lifetime] : resource_lifetimes) {
                    if (lifetime.first_pass_index == i) {
                        const render_graph::CreationCommand& desc = hashed_to_desc_map[hashed_name];
                        hashed_to_virtual_map_dst[hashed_name]    = acquire_func(desc);
                    }
                }

                for (render_graph::ImageBarrier& image_barrier : render_pass.compiled_image_barriers) {
                    // temporary set 'storage_index' as this. Now it is broken, but we have to store this virtual index somehow;
                    // we will translate this 'storage_index' into the real id in 'fe::RenderGraph::SetupResourceBindings()' later
                    image_barrier.handle.storage_index = graphics::TextureHandle::from_packed(hashed_to_virtual_map_dst[image_barrier.handle.hashed_name]); // be careful : hack
                }

                for (render_graph::BufferBarrier& buffer_barrier : render_pass.compiled_buffer_barriers) {
                    // temporary set 'storage_index' as this. Now it is broken, but we have to store this virtual index somehow;
                    // we will translate this 'storage_index' into the real id in 'fe::RenderGraph::SetupResourceBindings()' later
                    buffer_barrier.handle.storage_index = graphics::BufferHandle::from_packed(hashed_to_virtual_map_dst[buffer_barrier.handle.hashed_name]); // be careful : hack
                }

                for (const auto& [hashed_name, lifetime] : resource_lifetimes) {
                    if (lifetime.last_pass_index == i) {
                        const render_graph::CreationCommand& desc                  = hashed_to_desc_map[hashed_name];
                        size_t                               virtual_storage_index = hashed_to_virtual_map_dst[hashed_name];
                        release_func(desc, virtual_storage_index);
                    }
                }
            });
        }

    private:
        ResourceManager& m_ResourceManager;
        IRenderer&       m_Renderer;

        fe::Arena                             m_RenderPassesData{ 16 * 1024 };
        fe::typed_pointer_storage<RenderPass> m_RenderPasses{};
        // queue to execute only needed render passes
        std::vector<fe::pointer<RenderPass>> m_HandleQueue{};
    };

    template <typename T>
    void RenderPassDestroy<T>::operator()(RenderGraph* render_graph, RenderPassHandle<T> render_pass_handle) const {
        if (render_graph) {
            render_graph->RemovePass(render_pass_handle);
        }
    }

} // namespace fe

template <>
struct std::hash<fe::RenderGraph::ResourceHandle> {
    std::size_t operator()(const fe::RenderGraph::ResourceHandle& handle) const {
        std::size_t h1 = hash<fe::string_hash>()(handle.hashed_name);
        std::size_t h2 = hash<uint32_t>()(handle.version);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};
