/*===============================================

    Forr Engine

    File : main.hpp
    Role : the main file in ForrRuntime

        ForrRuntime is a thin wrapper to execute games made with Forr-Engine

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include <Forr/Core/path.hpp>
#include <Forr/Events/EventBus.hpp>
#include <Forr/Events/Events.hpp>
#include <Forr/Platform/IPlatformSystem.hpp>
#include <Forr/Platform/IWindow.hpp>
#include <Forr/ResourceManagement/ResourceManager.hpp>
#include <Forr/Graphics/IRenderer.hpp>
#include <Forr/Graphics/RenderGraph.hpp>
#include <Forr/Graphics/DefaultRenderPasses.hpp>
#include <Forr/ECS/Scene.hpp>
#include <Forr/Core/context.hpp>
#include <Forr/Core/dll_api.hpp>

template <typename Fn>
struct debug_a {
    debug_a(Fn&& fn) {
        this->fn = fn;
    }
    ~debug_a() {
        fn();
    }

    std::move_only_function<void()> fn{};
};

int main(int argc, char* argv[]) {
    // static variables

    static constexpr bool                is_editor{ false };
    static constexpr bool                validation_layers_enabled{ false };
    static constexpr fe::GraphicsBackend graphics_backend{ fe::GraphicsBackend::OpenGL };
    static constexpr fe::PlatformBackend platform_backend{ fe::PlatformBackend::GLFW };
    static constexpr fe::WindowDesc      primary_window_desc{
        .width         = 1920,
        .height        = 1080,
        .name          = "ForrRuntime - Example",
        .monitor_index = 0,
        .vsync         = true,
        .is_fullscreen = false
    };

    // path

    fe::PATH.init(argv[0], is_editor);

    // event

    std::unique_ptr<fe::EventBus> main_event_bus{};
    main_event_bus = std::make_unique<fe::EventBus>();

    // platform

    std::unique_ptr<fe::IPlatformSystem> platform_system{};

    fe::PlatformSystemDesc platform_desc{};
    platform_desc.platform_backend = platform_backend;
    platform_desc.graphics_backend = graphics_backend;

    platform_system = fe::IPlatformSystem::Create(platform_desc, *main_event_bus);

    // window

    fe::WindowHandle primary_window_handle{};

    primary_window_handle = platform_system->CreateWindow(primary_window_desc);
    auto window_result    = platform_system->getWindow(primary_window_handle);
    if (!window_result) {
        fe::logging::fatal("Failed to get the primary window.\nWindow index was %llu", primary_window_handle);
        return 0;
    }

    // resource manager

    std::unique_ptr<fe::ResourceManager> resource_manager{};

    std::vector<std::filesystem::path> paths{}; // temp
    //paths.emplace_back(fe::PATH.getModelsPath() / "TatarSuzanne/TatarSuzanne.gltf");
    //paths.emplace_back(fe::PATH.getModelsPath() / "PirateRoom/PirateRoom.gltf");

    fe::ResourceManagerDesc resource_manager_desc{};
    resource_manager_desc.graphics_backend = graphics_backend;

    resource_manager = std::make_unique<fe::ResourceManager>(resource_manager_desc);
    resource_manager->CreateDefaultResources();
    resource_manager->SetupSceneResources(paths); // TODO : rewrite this

    // renderer

    std::unique_ptr<fe::IRenderer> renderer{};

    fe::RendererDesc renderer_desc{};
    renderer_desc.platform_backend    = platform_backend;
    renderer_desc.graphics_backend    = graphics_backend;
    renderer_desc.application_name    = primary_window_desc.name;
    renderer_desc.primary_window_desc = primary_window_desc;
    renderer_desc.validation_enabled  = validation_layers_enabled;

    renderer = fe::IRenderer::Create(renderer_desc, *platform_system, primary_window_handle, *resource_manager);

    // render graph

    std::unique_ptr<fe::RenderGraph> render_graph{};

    render_graph = std::make_unique<fe::RenderGraph>(*resource_manager, *renderer);

    fe::logging::debug("EXE RenderGraph size: %llu, ptr: %p", sizeof(fe::RenderGraph), render_graph.get());

    fe::logging::debug("engine render graph ptr : %p", render_graph.get());

    // registry

    std::unique_ptr<entt::registry> registry = std::make_unique<entt::registry>();

    fe::context engine_context{};
    engine_context.emplace(*main_event_bus);
    engine_context.emplace(*platform_system);
    engine_context.emplace(primary_window_handle);
    engine_context.emplace(*resource_manager);
    engine_context.emplace(*renderer);
    engine_context.emplace(*render_graph);
    engine_context.emplace(*registry);

    std::filesystem::path library_full_path = std::filesystem::path(argv[1]);
    if (!std::filesystem::exists(library_full_path)) {
        library_full_path = fe::PATH.getExecutablePath().parent_path() / library_full_path;
    }

    fe::logging::debug("Render passes count : %llu",
                       render_graph->debug_render_passes_count());

    fe::dll_api::module_context loaded_library{ library_full_path };
    loaded_library.load_application_desc_symbol();
    loaded_library.initialize_application(engine_context);

    fe::logging::debug("Render passes count : %llu",
                       render_graph->debug_render_passes_count());

    // main loop

    fe::warm_up_registry<fe::component::AllComponents>(*registry);

    debug_a a{ [&]() {
        fe::logging::debug("Render passes count : %llu",
                           render_graph->debug_render_passes_count());
    } };

    size_t time{};

    while (window_result->IsOpen()) {
        loaded_library.reload_if_changed(engine_context);
        loaded_library.update_application(engine_context);

        if (time % 1000 == 0)
            fe::logging::debug("Render passes count : %llu",
                               render_graph->debug_render_passes_count());

        time++;
    }

    loaded_library.release_application(engine_context);

    fe::logging::debug("Render passes count : %llu",
                       render_graph->debug_render_passes_count());

    return 0;
}
