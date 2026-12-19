/*===============================================

    Forr Engine

    File : Application.cpp
    Role : main class / almost everything in this class should be in 'main.cpp' of the actual game/user

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#include "Forr/PCH/pch.hpp"
#include "Forr/Application.hpp"

#include "Forr/Core/path.hpp"

#include <iostream>

// TODO : remove this. This should be in 'main.cpp' of the user
namespace fe {
    //static entt::registry                            m_Registry{};        // temp
    //static graphics::ParameterHandle                 m_ParameterHandle{}; // temp
    //static std::vector<fe::pointer<resource::Model>> m_Models{};          // temp
    //static std::vector<entt::entity>                 m_Entities{};        // temp
    //static float                                     m_Time{};            // temp
    //static entt::entity                              m_Camera{};
} // namespace fe

fe::Application::Application(const ApplicationDesc& desc) {
    //if (!desc.args.empty())
    //    PATH.init(std::string_view{ desc.args[0] }, true);
    //else
    //    PATH.init("", true);

    //m_MainEventBus = std::make_unique<EventBus>();
    //m_InputSystem  = std::make_unique<InputSystem>(*m_MainEventBus);

    //m_InputSystem->AddAction("TurnAround+", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::R });
    //m_InputSystem->AddAction("TurnAround-", KeyboardAction{ .mods = input::KeyMods::SHIFT, .code = input::KeyCode::R });
    //m_InputSystem->AddAction("W", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::W });
    //m_InputSystem->AddAction("S", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::S });
    //m_InputSystem->AddAction("A", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::A });
    //m_InputSystem->AddAction("D", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::D });
    //m_InputSystem->AddAction("Z", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::Z });
    //m_InputSystem->AddAction("X", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::X });
    //m_InputSystem->AddAction("C", KeyboardAction{ .mods = input::KeyMods::NONE, .code = input::KeyCode::C });

    //m_TransformSystem = std::make_unique<TransformSystem>(m_Registry);
    //m_CameraSystem    = std::make_unique<CameraSystem>(m_Registry);

    //m_Registry.on_destroy<component::Transform>().connect<&entt::registry::remove<component::LocalToWorld>>();

    //this->InitializePlatformSystem(desc);
    //this->InitializeResourceManager(desc);
    //this->InitializePrimaryWindow(desc);
    //this->InitializeRenderer(desc);

    //m_Renderer->InitializeGPUResources();
}

void fe::Application::Run() {
    //while (m_PrimaryWindow->IsOpen()) {
    //    m_PrimaryWindow->PollEvents();

    //    m_InputSystem->Clear();

    //    m_MainEventBus->DispatchAll();
    //    m_MainEventBus->Clear();

    //    m_Renderer->BeginFrame();

    //    m_Time += 0.5f;

    //    //m_Registry.patch<TransformComponent>(m_Entities[0], [&](TransformComponent& transform_component) {
    //    //    transform_component.position.x = (m_InputSystem->GetActionValue(fe::make_hash("W")) - m_InputSystem->GetActionValue(fe::make_hash("S"))) * 0.01f;
    //    //    transform_component.position.y = (m_InputSystem->GetActionValue(fe::make_hash("A")) - m_InputSystem->GetActionValue(fe::make_hash("D"))) * 0.01f;
    //    //
    //    //    transform_component.rotation.z = m_Time;
    //    //});

    //    //auto& transform_component = m_Registry.get<TransformComponent>(m_Entities[2]);

    //    m_Registry.patch<component::Transform>(m_Camera, [&](component::Transform& transform_component) {
    //        //auto& camera_component = m_Registry.get<CameraComponent>(m_Camera);

    //        transform_component.position.x += (m_InputSystem->GetActionValue(fe::make_hash("A")) - m_InputSystem->GetActionValue(fe::make_hash("D"))) * 0.01f;
    //        transform_component.position.z += (m_InputSystem->GetActionValue(fe::make_hash("W")) - m_InputSystem->GetActionValue(fe::make_hash("S"))) * 0.01f;

    //        float delta_x = m_InputSystem->GetActionValue(fe::make_hash("Z")) * 0.1f;
    //        float delta_y = m_InputSystem->GetActionValue(fe::make_hash("X")) * 0.1f;
    //        float delta_z = m_InputSystem->GetActionValue(fe::make_hash("C")) * 0.1f;

    //        glm::quat rotation_step = glm::quat(glm::vec3(delta_x, delta_y, delta_z));

    //        transform_component.rotation = transform_component.rotation * rotation_step;
    //    });

    //    m_TransformSystem->OnUpdate();
    //    m_CameraSystem->OnUpdate();

    //    RenderGraphCollector<component::Transform,
    //                         component::Camera,
    //                         component::ViewProjection,
    //                         component::LocalToWorld,
    //                         component::Model,
    //                         component::Light>
    //        collector{ m_Registry };

    //    auto render_command_list = m_RenderGraph->Execute(collector.getRegistry());

    //    m_Renderer->EndFrame(render_command_list);
    //}
}

void fe::Application::InitializePlatformSystem(const ApplicationDesc& desc) {
    //PlatformSystemDesc platform_desc{};
    //platform_desc.platform_backend = desc.platform_backend;
    //platform_desc.graphics_backend = desc.graphics_backend;

    //m_PlatformSystem = IPlatformSystem::Create(platform_desc, *m_MainEventBus);
}

void fe::Application::InitializeResourceManager(const ApplicationDesc& desc) {
    //std::vector<std::filesystem::path> paths{}; // temp
    //paths.emplace_back(PATH.getModelsPath() / "TatarSuzanne/TatarSuzanne.gltf");
    //paths.emplace_back(PATH.getModelsPath() / "PirateRoom/PirateRoom.gltf");

    //ResourceManagerDesc resource_manager_desc{};
    //resource_manager_desc.graphics_backend = desc.graphics_backend;

    //m_ResourceManager = std::make_unique<ResourceManager>(resource_manager_desc);
    //m_ResourceManager->CreateDefaultResources();
    //m_ResourceManager->SetupSceneResources(paths); // TODO : rewrite this

    //m_Models.emplace_back() = m_ResourceManager->ImportResource<resource::Model>(PATH.getModelsPath() / "TatarSuzanne\\TatarSuzanne.gltf");
    ////m_Models.emplace_back() = m_ResourceManager->ImportResource<resource::Model>(PATH.getModelsPath() / "FlightHelmet\\FlightHelmet.gltf");
    //m_Models.emplace_back() = m_ResourceManager->ImportResource<resource::Model>(PATH.getModelsPath() / "Plane\\plane.glb");

    //for (auto& model : m_Models) {
    //    m_Entities.emplace_back() = m_Registry.create();
    //    m_Registry.emplace<component::Model>(m_Entities.back(), model);
    //    m_Registry.emplace<component::Transform>(m_Entities.back());
    //}

    //component::Light light_component{};

    ////glm::mat4 proj = glm::perspective(glm::radians(45.0f),
    ////                                  1920.0f / 1080.0f,
    ////                                  0.1f,
    ////                                  1000.0f);

    ////glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 5.0f),
    ////                             glm::vec3(0.0f, 0.0f, 0.0f),
    ////                             glm::vec3(0.0f, 1.0f, 0.0f));

    //glm::mat4 proj = glm::ortho(-35.0f, 35.0f, -35.0f, 35.0f, 0.1f, 1000.0f);
    //glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 35.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    //light_component.transform = proj * view;

    //m_Entities.emplace_back() = m_Registry.create();
    //m_Registry.emplace<component::Light>(m_Entities.back(), light_component);

    //m_Camera = m_Registry.create();
    //m_Registry.emplace<component::Camera>(m_Camera,
    //                                      component::Camera{ .camera_settings = component::Camera::PerspectiveSettings{
    //                                                             .fov          = glm::radians(45.0f),
    //                                                             .aspect_ratio = 1920.0f / 1080.0f,
    //                                                             .near_plane   = 0.1f,
    //                                                             .far_plane    = 1000.0f },
    //                                                         .is_primary = true });
    //m_Registry.emplace<component::Transform>(m_Camera, component::Transform{ .position = glm::vec3{ 8.0f, 3.0f, 5.0f } });
}

void fe::Application::InitializePrimaryWindow(const ApplicationDesc& desc) {
    //m_PrimaryWindowHandle = m_PlatformSystem->CreateWindow(desc.primary_window_desc);
    //auto window_result    = m_PlatformSystem->getWindow(m_PrimaryWindowHandle);
    //if (!window_result) {
    //    fe::logging::error("Failed to get the primary window.\nWindow index was %llu", m_PrimaryWindowHandle);
    //    return;
    //}
    //m_PrimaryWindow = window_result;
}

void fe::Application::InitializeRenderer(const ApplicationDesc& desc) {
    //RendererDesc renderer_desc{};
    //renderer_desc.platform_backend    = desc.platform_backend;
    //renderer_desc.graphics_backend    = desc.graphics_backend;
    //renderer_desc.application_name    = desc.application_name;
    //renderer_desc.primary_window_desc = desc.primary_window_desc;
    //renderer_desc.validation_enabled  = desc.validation_enabled;

    //m_Renderer = IRenderer::Create(renderer_desc, *m_PlatformSystem, m_PrimaryWindowHandle, *m_ResourceManager);

    //m_RenderGraph                      = std::make_unique<RenderGraph>(*m_ResourceManager, *m_Renderer);
    //auto shadow_pass_data_mapped       = m_RenderGraph->AddPass<ShadowPass>("Shadow Pass");            // TODO : make a storage for this mapped data
    //auto forward_pass_data_mapped      = m_RenderGraph->AddPass<ForwardPass>("Forward Pass");          // TODO : make a storage for this mapped data
    //auto post_process_pass_data_mapped = m_RenderGraph->AddPass<PostProcessPass>("Post Process Pass"); // TODO : make a storage for this mapped data

    //auto create_command_list = m_RenderGraph->Compile();
    //auto mapping_result      = m_Renderer->CreateRenderGraphResources(create_command_list);
    //m_RenderGraph->SetupResourceBindings(mapping_result);
}
