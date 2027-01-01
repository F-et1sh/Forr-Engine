# Forr-Engine Devlog

## 01.01.2027
### Goal
    provide atlases
    remove 'fe::Application'
    provide the unique handles logic to 'fe::InputSystem'

### Done
    pivot provided to 'fe::component::Transform'
    pivot removed from 'fe::component::Transform' ( moved it into the specialized components, because mesh and sprite need different 'pivots' )

### Problem
    -

## 31.12.2026
### Goal
    provide hacks to launch shadows till the next year
    provide atlases
    remove 'fe::Application'
    provide the unique handles logic to 'fe::InputSystem'

### Done
    'fe::IRenderer::StartShadowPassTemp()'/'fe::IRenderer::EndShadowPassTemp()' added
    'fe::IRenderer::HandleRenderCommands()' and 'fe::IRenderer::EndFrame()' are different methods now
    everything rendered successfully, time to work with on the game

### Problem
    -

## 30.12.2026
### Goal
    provide atlases
    provide samplers caching
    remove bindless from OpenGL and use texture arrays ( for both backends ) --> use texture arrays for OpenGL and bindless for Vulkan
    remove 'fe::Application'
    provide the unique handles logic to 'fe::InputSystem'

### Done
    little fixes, the air-bug fixed
    texture buckets with different sizes provided
    'fe::IRenderer::GetOrCreateTextureMetadata()' added
    'fe::RendererOpenGL::getOrCreateSampler()' added
    'fe::IRenderer::GetOrCreateSamplerID()' added
    'fe::IRenderer::BindTextures()' added
    'fe::IRenderer::GetOrCreateTextureMetadata()' --> 'fe::IRenderer::GetOrCreateTextureMetadataID()'

### Problem
    -

## 29.12.2026
### Goal
    provide 'glVertexAttribIPointer'
    provide atlases
    provide samplers caching
    remove bindless from OpenGL and use texture arrays ( for both backends )
    remove 'fe::Application'
    provide the unique handles logic to 'fe::InputSystem'

### Done
    bugs in 'fe::TextureImporter' fixed
    'instance_id' provided for OpenGL ( that 'glVertexAttribIPointer' )
    Slang now compiles GLSL for OpenGL
    'fe::emplace_if_missing' added
    'fe::component::Relationship' added to the FORR_COMPONENT_LIST

### Problem
    got an air-bug

## 28.12.2026
### Goal
    provide 'glVertexAttribIPointer'
    provide atlases
    provide samplers caching
    remove bindless from OpenGL and use texture arrays ( for both backends )
    remove 'fe::Application'
    provide the unique handles logic to 'fe::InputSystem'

### Done
    Slang is compiled as column major by default now
    Slang column major removed

### Problem
    I don't know how does the matrices work; lack of sleep

## 27.12.2026
### Goal
    remove 'fe::Application'
    remove bindless from OpenGL and use texture arrays ( for both backends )

### Done
    'fe::gl::Sampler' added
    test of 'Sampler2DArray' of 16x16 textures

### Problem
    -

## 26.12.2026
### Goal
    remove 'fe::Application'
    remove bindless from OpenGL and use texture arrays ( for both backends )

### Done
    searching for 'Texture2DArray'

### Problem
    -

## 23.12.2026
### Goal
    remove 'fe::Application'
    remove bindless from OpenGL and use texture arrays ( for both backends )

### Done
    submodules reloaded, an access violation bug in Moss-And-Stone has solved, but textures are not rendered

### Problem
    driver problems, Cross-API compatibility, OpenGL bindless textures, I hate people who develop drivers in general, and the Khronos Group in particular

## 22.12.2026
### Goal
    remove 'fe::Application'

### Done
    'FORR_NO_UNIQUE_ADDRESS' fixed. 'fe::pointer' now weighs 8 bytes ( empty custom fields bug fixed ). custom fields --> medatada ( 'fe::pointer<>::CustomFields' --> 'fe::pointer<>::Metadata' )

### Problem
    -

## 21.12.2026
### Goal
    provide relationship logic in general and especially in the 'fe::TransformSystem'
    remove 'fe::Application'
    provide smart 'fe::SlangParser::loadModule()', which will load all dependencies and check for double loading ( moved to 'not-not-but.md' )
    provide errors handling in OpenGL backend ( moved to 'not-not-but.md' )
    provide better logging ( moved to 'not-not-but.md' )

### Done
    'fe::component::Relationship' added
    'fe::component::Relationship::attach_child_to_parent()' and 'fe::component::Relationship::detach_child_from_parent()' done
    destory, remove and erase functions provided for 'fe::ReactiveRegistry'. 'fe::component::Relationship::run_for_all_children()' added
    relationship logic provided in 'fe::TransformSystem'
   
### Problem
    -

## 20.12.2026
### Goal
    remove 'fe::Application'
    provide smart 'fe::SlangParser::loadModule()', which will load all dependencies and check for double loading
    provide errors handling in OpenGL backend
    provide better logging

### Done
    'fe::CameraSystem' reworked
    some OpenGL fixes
    trying to fix 'fe::SlangParser' sets and bindings
    trying to fix OpenGL bindings
    trying to fix Slang bindings
    'fe::RenderSystem' removed ( unused )

### Problem
    I hate Slang, its reflection API and whole Khronos Group

## 19.12.2026
### Goal
    remove 'fe::Application'
    provide smart 'fe::SlangParser::loadModule()', which will load all dependencies and check for double loading
    provide errors handling in OpenGL backend
    provide better logging

### Done
    dirty materials updating removed from OpenGL backend ( now it's in RenderSystem )
    'fe::ResourceManager::GetHashedPathToHandleMap()' added. double loading prevented
    Slang temporary fixed
    'fe::RenderGraphCollector' removed from 'fe::RenderGraph'
    'fe::TransformSystem' reworked

### Problem
    -

## 18.12.2026
### Goal
    create tools to make materials' creation easier ( moved to 'not-not-but.md' )
    provide errors handling in OpenGL backend

### Done
    'fe::typed_pointer_storage<>' bug fixed
    'fe::IRenderer::GetTextureBindlessHandle()' added

### Problem
    -

## 14.12.2026
### Goal
    create tools to make materials' creation easier
    provide parameter, material data and pipeline destroying via the 'fe::unique_handle'. it may crash the dll<->exe application in the future ( moved to 'not-not-but.md' ) 

### Done
    'Graphics/Shared.hpp' added. 'Scripts/copy_to_shader.bat' added
    'fe::graphics::ParameterSpecializationErrors' filled
    forcing Slang to use std430
    
### Problem
    lack of time, Slang bugs

## 13.12.2026
### Goal
    provide passing objects' IDs to GPU ( via the 'glVertexAttribDivisor()' )
    fix Slang bug of including hpp files
    create tools to make materials' creation easier
    provide parameter, material data and pipeline destroying via the 'fe::unique_handle'. it may crash the dll<->exe application in the future

### Done
    Slang bug fixed
    now 'fe::ResourceManager::GetMaterialBufferData()' returns 'std::span<const std::byte>'. 'fe::ResourceManager::m_MaterialsSamplers' removed ( unused, using std::vector<> inside of the 'fe::resource::Material' now )
    'fe::IRenderer::BuildSpecializedParameterDesc()' provided
    
### Problem
    -

## 12.12.2026
### Goal
    create tools to make materials' creation easier

### Done
    a bug with materials fixed
    'fe::ResourceStorage', 'fe::ResourceImporter' and 'fe::ResourceCreator' are removed, because they all were too small. now everything in the 'fe::ResourceManager'

### Problem
    -

## 07.12.2026
### Goal
    make materials logic usable
    provide parents logic for the 'fe::component::Transform' ( moved to 'not-now-but.md' )

### Done
    materials now updates in the 'fe::IRenderer::BeginFrame()'
    a bug in 'fe::ResourceManager' fixed

### Problem
    -

## 06.12.2026
### Goal
    move rendering logic from external dll to the host exe
    provide logic to initialize user data in ECS systems and RenderGraph render passes
    provide parents logic for the 'fe::component::Transform'

### Done
    rendering logic moved to the host exe
    'user context' logic added to 'fe::dll_api::module_context'
    splitted the 'release' and 'free' logic in the ECS systems
    arguments passing for the user data in ECS systems and RenderGraph render passes provided
    scoped handle for systems provided
    'lifetime_tracker' added
    'fe::RenderGraphCollector' got better
    'fe::PATH' fixed
    dll<->exe memory bug with systems fixed
    
### Problem
    -

## 05.12.2026
### Goal
    remove debug 'pollution'

### Done
    copy-constructor prevented and move-constructor added for 'fe::typed_pointer_storage'. RenderGraph fixed. RTTI enabled in debug mode
    debug 'pollution' removed. hot reload bug fixed
    removed inheritance and RTTI logic from POD shader reflection structures. using composition instead

### Problem
    lack of time because of the school

## 29.11.2026
### Goal
    fix the crash after hot reload

### Done
    terrible bug in 'Core/pointer.hpp' fixed
    second terrible bug in 'Core/pointer.hpp' found

### Problem
    -

## 28.11.2026
### Goal
    provide hot reload
    create an extension for the 'Forr-Editor' ( moved to 'not-now-but.md' )
    provide 'set_system_enabled' and 'override_system' for the dll API ( moved to 'not-now-but.md' )
    create 'in-game' events ( moved to 'not-now-but.md' )

### Done
    temp directory logic provided
    hot reload is almost done

### Problem
    the hot reload works, but the application crashes, if you do one ( or maybe more ) hot reload(s) and close it

## 26.11.2026
### Goal
    solve the 'entt::registry' problem : try adding a custom component in dll
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll API
    create 'in-game' events
    write comments

### Done
    Forr/Core/tuple.hpp added; fe::warm_up_registry() added
    'fe::dll_api::module_context::own_scoped()' fixed
    fe::tuple_remove_last_element added
    'fe::RenderPassHandle<>::make_scoped()' added

### Problem
    -

## 25.11.2026
### Goal
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll API
    create 'in-game' events

### Done
    a horrible bug in 'fe::typed_pointer_storage::clear()' fixed
    'fe::unique_handle' added. dll-exe memory management problem seems like solved
    'static operator()' removed, using 'operator()const' instead because of IntelliSense

### Problem
    -

## 24.11.2026
### Goal
    create unified context that can contain any type of systems
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll API
    create 'in-game' events
    redesign the dll_api.hpp logic

### Done
    fe::context added. fe::type_registry got better. FORR_NORETURN added
    fe::context::replace() and fe::context::emplace_or_replace() added
    RenderPassConcept fixed
    C++ ABI is almost done. dll_api.hpp's logic redesigned
    proxy systems for the dll module in progress

### Problem
    -

## 23.11.2026
### Goal
    create C++ ABI
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll api
    provide executing stages ( priorities ) for the systems
    create 'in-game' events
    redesign the dll_api.hpp logic
    'Forr/ECS/Systems.hpp' --> 'Forr/ECS/Scene.hpp'

### Done
    the 'thin wrapper' logic in progress
    'Forr/ECS/Helpers.hpp' --> 'Forr/ECS/Systems.hpp'
    'fe::fixed_string' and 'fe::typed_pointer_storage' got better
    'fe::RenderGraph::RemovePass' added
    'fe::resource::Material::MaterialLayoutKey::shader_file_data' --> 'fe::resource::Material::MaterialLayoutKey::shader_file_data_ptr'
    licenses fixed : 'All rights reseved.' --> 'SPDX-License-Identifier: MIT'. 'Farrakh' --> 'Farrah' ( the new way to write my name )
    'Forr/ECS/Systems.hpp' --> 'Forr/ECS/Scene.hpp'

### Problem
    -

## 22.11.2026
### Goal
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll api
    'dll_module_api.hpp'/'dll_module_api.cpp' --> 'dll_api.hpp'/'dll_api.cpp'
    provide executing stages ( priorities ) for the systems
    create 'in-game' events
    redesign the dll_api.hpp logic

### Done
    some optimizations in 'DefaultPipelineBuilders.hpp', 'SlangParser.hpp' and 'SlangParser.cpp'
    'dll_module_api.hpp'/'dll_module_api.cpp' --> 'dll_api.hpp'/'dll_api.cpp'
    'Forr/ECS/Helpers.hpp' added
    some fixes in 'Forr/Core/string.hpp' and 'Forr/Events/EventBus.hpp'

### Problem
    -

## 21.11.2026
### Goal
    create an extension for the 'Forr-Editor'
    provide 'set_system_enabled' and 'override_system' for the dll api
    'dll_module_api.hpp'/'dll_module_api.cpp' --> 'dll_api.hpp'/'dll_api.cpp'
    provide executing stages ( priorities ) for the systems
    create 'in-game' events
    redesign the dll_module_api.hpp logic

### Done
    'ForrRuntime' added. dll<->exe communication done

### Problem
    school and lack of time

## 15.11.2026
### Goal
    provide modules to load the game as a dll

### Done
    'string_raw' added, names in 'type_registry.hpp' fixed, 'dll_module_api.hpp' added
    added a lot of helper to with with EnTT
    dll_module_api.hpp/dll_module_api.cpp in process ( or almost done )

### Problem
    -

## 14.11.2026
### Goal
    implement scene camera as 'std::variant<fe::PerspectiveCamera, fe::OrthographicCamera>'

### Done
    CameraComponent::OrthographicCamera and CameraComponent::PerspectiveCamera processing in CameraSystem added
    'fe::*Component' --> 'fe::component::*'
    'fe::Camera' removed ( unused )
    ReactiveRegistry added

### Problem
    school and lack of sleep

## 08.11.2026
### Goal
    create 'fe::OrthographicCamera' and 'fe::PerspectiveCamera'
    implement scene camera as 'std::variant<fe::PerspectiveCamera, fe::OrthographicCamera>'

### Done
    CameraSystem added
    CameraComponent::OrthographicCamera and CameraComponent::PerspectiveCamera added

### Problem
    skypjack doesn't know what is 'backward compatibility'
    and I'm very inattentive

## 07.11.2026
### Goal
    implement scene camera

### Done
    string hashing got better
    InputSystem done ( without joystick and gamepad support )
    CameraComponent added
    TransformSystem added. minimal movement done
    Gimbal Lock fixed

### Problem
    -

## 06.11.2026
### Goal
    mark wchar_t as deprecated and migrate to UTF-8
    provide InputSystem
    provide scan codes logic

### Done
    'Slang Reflection API vs Unicode' fixed
    string.hpp reworked
    'fe::StringHash' --> 'fe::string_hash'
    'fe::events' --> 'fe::event'. InputSystem's minimal version is done

### Problem
    -

## 04.11.2026
### Goal
    provide InputSystem
    provide scan codes logic

### Done
    'Forr/Core/Events' --> 'Forr/Events'
    'Forr/Core/input.hpp' --> 'Forr/Input/InputTypes.hpp'
    InputManager added
    InputManager --> InputSystem
    string.hpp now supports std::wstring/std::wstring_view. FORR_CLASS_COPYABLE added. fe::shader::*'s aggregate structures problem solved
    solving bugs

### Problem
    -

## 03.11.2026
### Goal
    provide InputManager
    provide scan codes logic

### Done
    thinking about the InputManager

### Problem
    -

## 01.11.2026
### Goal
    provide scan codes logic
    use 'fe::ApplicationContext' -- idea removed
    Event System

### Done
    context.hpp added
    guid.hpp -> type_registry.hpp
    'fe::type_registry' --> 'fe::type_registry<typename Category>'
    events provided and everything's working fine

### Problem
    end of Anvifen one-month therapy, feeling tired from the morning

## 31.10.2026
### Goal
    provide scan codes logic
    Event System
    create some 'fe::ApplicationContext'
        to not pass every 'fe::ResourceManager&', 'fe::EventBus&', 'fe::IRenderer&' and others one by one

### Done
    some little fixes. 'fe::ApplicationContext' in progress

### Problem
    sleep problem, feel very bad after 12 ( +2 during the day ) hours of sleep

## 29.10.2026
### Goal
    Event System

### Done
    'fe::event::KeyEvent' --> 'fe::event::KeyButtonEvent'
    'fe::inputs::InputAction' --> 'fe::inputs::Action'
    'fe::inputs::*' --> 'fe::input::*'
    'fe::event::KeyButtonEvent' --> 'fe::event::KeyButton'
    'fe::event::MouseButtonEvent' --> 'fe::event::MouseButton'
    scan code in progress

### Problem
    School & lack of sleep

## 26.10.2026
### Goal
    Event System

### Done
    GLFWTranslators.hpp added

### Problem
    -

## 25.10.2026
### Goal
    Event System

### Done
    MS Visual Studio finally fixed after long time
    EventBus in progress
    EventBus seems like done
    EventBus::unsubscribe() added
    Events.hpp added
    fe::input::* and fe::events::* and some enum classes and structures added

### Problem
    -

## 24.10.2026
### Goal
    Event System

### Done
    EventBus added. #include "pch.hpp" --> #include "Forr/PCH/pch.hpp"
    EventBus::type_registry added. fe::render_graph::CommandList fixed

### Problem
    School & lack of sleep

## 18.10.2026
### Goal
    -

### Done
    cull mode provided for OpenGL

### Problem
    Slang Reflection API VS UNICODE file paths

## 17.10.2026
### Goal
    -

### Done
    'Camera.hpp' GLM include fixed

### Problem
    -

## 16.10.2026
### Goal
    fix glad
    fix file paths
    provide helper functions for descriptors creation

### Done
    helpers in progress. fe::hashed_string_view<> error fixed
    shadows provided
    fix file paths
    spirv-reflect license copying fixed
    glad submodule added

### Problem
    RenderGraph architecture

## 15.10.2026
### Goal
    provide helper functions for descriptors creation

### Done
    fe::typed_pointer_storage<>::create() bug fixed

### Problem
    -

## 12.10.2026
### Goal
    -

### Done
    fe::string_hash() --> fe::make_string_hash(). fe::wstring_hash() --> fe::make_wstring_hash()
    PostProcessing fixed
    classes with no FORR_API fixed
    ThirdParty added to .gitignore
    ThirdParty removed from the history

### Problem
    Bad RenderGraph. Willing to rewrite RenderGraph

## 11.10.2026
### Goal
    -

### Done
    PostProcessPass added. fe::RenderPassTraits --> fe::RenderPassConcept. 'fe::SlangParser::specialize()' fixed

### Problem
    -

## 10.10.2026
### Goal
    -

### Done
    #include "..." --> #include "Forr/..." for the engine code

### Problem
    -

## 09.10.2026
### Goal
    provide 'fe::pointer_creator_t'

### Done
    fe::pointer_creator_t --> fe::pointer<>::CustomFields::operator() / in progress
    custom fields somehow provided

### Problem
    Inattention and crazy SFINAE

## 08.10.2026
### Goal
    provide reflection

### Done
    descriptors and push constants parsing provided
    FORR_MOVABLEONLY provided
    reflection is done / two objects rendered correctly

### Problem
    -

## 07.10.2026
### Goal
    provide reflection

### Done
    reflection in progress : entry point reflection provided

### Problem
    -

## 06.10.2026
### Goal
    create ExternalSources.lib project and move all external sources into it
    remove PCH from most of the files
    place FORR_API macros
    provide reflection

### Done
    GLM added to PCH
    FORR_API now only in needed classes
    ExternalSources.lib added. Project compilation, when changing one file now is ~5 seconds

### Problem
    -

## 05.10.2026
### Goal
    rewrite ShaderImporter
    provide entry points' reflection
    move GPU resource manager's logic into its renderer ( remove it )
    translate old system of GPU resource manager to the new one ( updated 'fe::typed_pointer_storage' )
    remove PCH from most of the files

### Done
    fe::IRenderer::CreateGPUResources() --> fe::IRenderer::CreateRenderGraphResources(). RenderGraph buffers creation provided for OpenGL
    RenderGraph logic normilized ( looks terrible, needs to be rewritten )
    resource creation provided for OpenGL
    OpenGLResourceManager removed
    fe::pointer<> problems fixed
    RenderGraphTypes.hpp and ShaderReflection.hpp added. VulkanResourceManager removed
    fixing fe::pointer<> again
    std::optional<T&> fe::ResourceManager::GetResource() --> ( temporarily ) T* fe::ResourceManager::GetResource()
    the project finally compiled
    reflections and rewriting ShaderImporter in progress
    dllexport/dllimport problem solving in progress

### Problem
    -

## 04.10.2026
### Goal
    provide entry points' reflection
    add 'fe::hashed_string_view'
    move GPU resource manager's logic into its renderer ( remove it )
    move GPU handles and some IDs ( PipelineID, ParameterID ) to new 'fe::graphics::'
    translate old system of GPU resource manager to the new one ( updated 'fe::typed_pointer_storage' )
        also remove 'fe::GPUHandle<>', use 'fe::pointer<>' instead
    remove PCH from most of the files

### Done
    fixed IntelliSense
    Slang source code compilation done. hashed_string_view added
    types.hpp removed. 'fe::GPUHandle<>' removed

### Problem
    -

## 03.10.2026
### Goal
    provide entry points' reflection
    add 'fe::hashed_string_view'
    move GPU resource manager's logic into its renderer ( remove it )
    move GPU handles and some IDs ( PipelineID, ParameterID ) to new 'fe::graphics::'
    translate old system of GPU resource manager to the new one ( updated 'fe::typed_pointer_storage' )
        also remove 'fe::GPUHandle<>', use 'fe::pointer<>' instead
    remove PCH from most of the files

### Done
    Slang source code compilation in progress
    
### Problem
    -

## 30.09.2026
### Goal
    add 'fe::hashed_string_view'
    move GPU resource manager's logic into its renderer ( remove it )
    move GPU handles and some IDs ( PipelineID, ParameterID ) to new 'fe::graphics::'
    translate old system of GPU resource manager to the new one ( updated 'fe::typed_pointer_storage' )
        also remove 'fe::GPUHandle<>', use 'fe::pointer<>' instead

### Done
    'fe::shader::SourceCode' added ( again ), 'fe::shader::ProgramSources' added
    'fe::SlangParser::BuildShaderSources()' in progress
    
### Problem
    -

## 28.09.2026
### Goal
    'fe::OpenGLDescriptorRing' --> 'fe::OpenGLParameterRing'
    move GPU resource manager's logic into its renderer ( remove it )
    move GPU handles and some IDs ( PipelineID, ParameterID ) to new 'fe::graphics::'
    provide parameters destroying
    provide API to create and bind pipeline via 'fe::IRenderer' ( for OpenGL )
    translate old system of GPU resource manager to the new one ( updated 'fe::typed_pointer_storage' )
        also remove 'fe::GPUHandle<>', use 'fe::pointer<>' instead

### Done
    deferred deletion queue done ( for OpenGL )
    'fe::OpenGLDescriptorRing' --> 'fe::OpenGLParameterRing'
    pipeline creation in progress

### Problem
    Lack of sleep

## 26.09.2026
### Goal
    provide API to create and bind pipeline via 'fe::IRenderer' ( for OpenGL )
    make the project compile
    create minimal user interface to use the engine as a framework

### Done
    'fe::pointer<>' upgrade. Now you can set how many bytes you want to spend on its handle and generation index
    'pointer.hpp' big update
    'pointer.hpp' update / 'fe::ParameterID' reworked
    parameters creation and binding provided for OpenGL ( destorying remaining )

### Problem
    -

## 25.09.2026
### Goal
    create render context to store parameters ( in fe::IRenderer )
    provide API to create and bind pipeline via 'fe::IRenderer' ( for OpenGL )
    make the project compile

    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

    move default resources from resource management's context to 'fe::ResourceStorage'

### Done
    slightly improved some const moments in 'fe::PathManager'

### Problem
    -

## 23.09.2026
### Goal
    create render context to store parameters ( in fe::IRenderer )
    provide API to create and bind pipeline via 'fe::IRenderer' ( for OpenGL )
    make the project compile

    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

    move default resources from resource management's context to 'fe::ResourceStorage'

### Done
    fe::ParameterDesc provided

### Problem
    -

## 20.09.2026
### Goal
    make the project compile

    provide API to create and bind pipeline via 'fe::IRenderer'
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

    move default resources from resource management's context to 'fe::ResourceStorage'

### Done
    PBRMaterialEffect --> PBREffectMaterial

### Problem
    -

## 19.09.2026
### Goal
    create fe::PBRPipelineBuilder

    make the project compile

    provide API to create and bind pipeline via 'fe::IRenderer'
    provide API to assemble a shader from 'resource::ShaderFileData' by collecting needed entry points and
        specializing them if needed, like Lego
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

    move default resources from resource management's context to 'fe::ResourceStorage'
    change 'fe::ResourceManager::GetResource()', make 'fe::ResourceManager' more hight-level, without changing 'fe::typed_pointer_storage'

### Done
    DefaultPipelineBuilders.hpp added
    'fe::ResourceManager::GetResource()' changed from 'T*'/'const T*' to 'std::optional<std::reference_wrapper<T>>'/'std::optional<std::reference_wrapper<const T>>'
    'fe::ResourceManager::GetResource()' changed from 'std::optional<std::reference_wrapper<T>>'/'std::optional<std::reference_wrapper<const T>>' to
        'std::optional<T&>'/'std::optional<const T&>'
    PBREffectBuilder, PBREffectError, PBREffectErrorCodes and PBRMaterialEffect added + some work with other engine systems, mostly graphics

### Problem
    -

## 18.09.2026
### Goal
    make the project compile

    provide API to create and bind pipeline via 'fe::IRenderer'
    provide API to assemble a shader from 'resource::ShaderFileData' by collecting needed entry points and
        specializing them if needed, like Lego
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

### Done
    trying to revive the project

### Problem
    -

## 15.09.2026
### Goal
    provide automatical functions for easier assembling 'fe::PipelineDesc'
    provide API to assemble a shader from 'resource::ShaderFileData' by collecting needed entry points and
        specializing them if needed, like Lego
    'fe::SlangParser' must able to assemble the Lego
    provide API to create and bind pipeline via 'fe::IRenderer'
    provide using one session in 'fe::SlangParser'
    provide resource GUIDs to prevent double-loading
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

### Done
    reviewed all my repositories' README.md and LICENSE ( changed to MIT )

### Problem
    Time-management problem : trying to resolve via 'time-management.md' since 13.09.2026
        this week is an experiment, when I'm trying hard to use the new 'time-management.md'
    YouTube
    School
    Procrastination

## 05.09.2026
### Goal
    provide API to create and bind pipeline via 'fe::IRenderer'
    provide API to assemble a shader from 'resource::ShaderFileData' by collecting needed entry points and
        specializing them if needed, like Lego
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

### Done
    working over the architecture

### Problem
    -

## 04.09.2026
### Goal
    rewrite 'fe::resource::ShaderFileData' - make it contain everything that was founded in the shader file
        and specialized versions of it. Then, provide specialization API for this
        'resource::MaterialLayout', 'resource::ShaderProgram' and 'resource::DescriptorSets' mustn't be unique CPU resources
    provide some 'material layout key' that will contain 'fe::pointer<fe::resource::ShaderFileData>' and some indices
        to reach needed material layout in the 'fe::resource::ShaderFileData'
    provide API to assemble a shader from 'resource::ShaderFileData' by collecting needed entry points and
        specializing them if needed, like Lego
    rewrite 'fe::MeshComponent'
    create unified hpp file for materials to be used by C++ and Slang

### Done
    ReflectedEntryPoint, SpecializationValue, SpecializationArgument, EntryPointSpecialization and ProgramSpecialization are added
    resource::ShaderProgram, resource::MaterialLayout and resource::DescriptorsLayout are removed
    'fe::IRenderer::CreatePipeline()' and 'fe::IRenderer::BindPipeline()' added

### Problem
    School : Russian language, Russian literature, Maths, Physics and deadlines

## 31.08.2026
### Goal
    create unified hpp file for materials to be used by C++ and Slang
    think about shader specializations : how to make them
    rewrite 'fe::MeshComponent'
    separate material and its specialized version as two different resources in resource manager
        do the same for all 'shader things'

### Done
    was thinking about shader's specialization
    
### Problem
    -

## 30.08.2026
### Goal
    think about shader specializations : how to make them
    separate material and its specialized version as two different resources in resource manager
        do the same for all 'shader things'

### Done
    bug fixed
    
### Problem
    -

## 29.08.2026
### Goal
    define what 'pipeline' is
    move 'material x shader' combination to render pass
    separate material and its specialized version as two different resources in resource manager

### Done
    'fe::OpenGLResourceManager::CreatePipeline()' and 'fe::OpenGLResourceManager::GetPipeline()' provided
    'fe::PipelineDesc' added

### Problem
    -

## 27.08.2026
### Goal
    move 'material x shader' combination to render pass
    separate material and its specialized version as two different resources in resource manager
    make a video for YouTube

### Done
    materials removed

### Problem
    -

## 26.08.2026
### Goal
    provide VertexLayout
    render the scene without specialized shader
    move 'material x shader' combination to render pass
    separate material and its specialized version as two different resources in resource manager
    make a video for YouTube

### Done
    VertexLayout added | render mode moved from primitive to pipeline desc
    rendered a scene without specialization

### Problem
    -

## 25.08.2026
### Goal
    provide VertexLayout
    separate material and its specialized version as two different resources in resource manager
    make a video for YouTube

### Done
    two objects rendered separately

### Problem
    -

## 24.08.2026
### Goal
    see a texture
    provide MDI
    separate material and its specialized version as two different resources in resource manager
    make a video for YouTube

### Done
    compilation speed up | trying to solve 'fe::ApplicationDesc' problem
    texture done
    model rendered correctly
    model is spinning
    two different spinning models almost done

### Problem
    unstable ABI ( seems just forgot to recompile the project )
    push constants doesn't work properly in OpenGL

## 23.08.2026
### Goal
    see a texture
    make a video for YouTube

### Done
    Cleared 'progress.md'. 'not-now-but.md' got better
    
### Problem
    -

## 22.08.2026
### Goal
    rework shader system : provide flexible API for user to manage Slang specialization
    see a texture
    remove resource manager and renderer from 'fe::render_graph::RenderGraphBuilder'
    setup rendering, stabilize the system

    provide same rendering for Vulkan
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    
    make a video for YouTube

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( provide logging macro to log current function automatically )

### Done
    $(SolutionDir) --> $(ProjectDir)..\
    update_submodule.bat updated
    'fe::PathManager' updated
    
### Problem
    -

## 20.08.2026
### Goal
    rework material system, then fix 'fe::SlangParser'
    provide an interface to create BDA for Vulkan and ByteAddressBuffer for OpenGL
    see a texture
    remove resource manager and renderer from 'fe::render_graph::RenderGraphBuilder'
    setup rendering, stabilize the system

    provide same rendering for Vulkan
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    
    make a video for YouTube

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    materials reworked | trying to fix 'fe::SlangParser'

### Problem
    got ill
    
## 19.08.2026
### Goal
    provide an interface to create BDA for Vulkan and ByteAddressBuffer for OpenGL
    see a texture
    remove resource manager and renderer from 'fe::render_graph::RenderGraphBuilder'
    setup rendering, stabilize the system

    provide same rendering for Vulkan
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    
    make a video for YouTube

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    whole day was trying to cope with Slang
    started providing 'std::expected'

### Problem
    got ill
    Slang Reflection API

## 17.08.2026
### Goal
    provide an interface to create BDA for Vulkan and ByteAddressBuffer for OpenGL
    see a texture
    remove resource manager and renderer from 'fe::render_graph::RenderGraphBuilder'
    setup rendering, stabilize the system

    provide same rendering for Vulkan
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    
    make a video for YouTube

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    searching info | trying to provide interface buffer for BDA/ByteAddressBuffer

### Problem
    tired

## 16.08.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    see a texture
    remove resource manager and renderer from 'fe::render_graph::RenderGraphBuilder'
    setup rendering, stabilize the system

    provide same rendering for Vulkan
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    
    make a video for YouTube

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    some fixes
    'fe::ResourceStorage::AllocateMaterialBufferRaw()' provided | new shader logic in progress
    search paths setting for 'fe::SlangParser' provided

### Problem
    -

## 15.08.2026
### Goal
    rewrite fe::MeshComponent
    pass object matrices to the GPU
    
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( fix double loading for resource management )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    false positive assertion fixed
    fe::RenderGraph::removeUnusedRenderPasses() bug fixed
    rendering works correctly | Slang Reflection API bindings problem fixed

### Problem
    -

## 14.08.2026
### Goal
    provide implementations for 'fe::IRenderer::CreateParameter()' and 'fe::IRenderer::WriteBuffer()'
    rewrite fe::MeshComponent
    pass object matrices to the GPU
    
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    fe::ParameterID provided | problem : if a buffer should be removed - I don't know how to do it
    fe::RendererOpenGL::WriteBuffer() provided
    code generation for resource management provided | compiling bugs fixed
    user-friendly interface for fe::IRenderer::WriteBuffer() provided

### Problem
    RenderDoc doesn't support OpenGL bindless textures

## 13.08.2026
### Goal
    separate pipeline and descriptors
    provide fe::ParameterID
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    DescriptorsLayout added, fe::IRenderer::SetPerFrameLayout() removed
    ParameterID added

### Problem
    Bad Slang Reflection API - there is no interfaces tracking or I can't find it anywhere in its docs or with AI

## 12.08.2026
### Goal
    see something on the screen
    fix specializations
    provide 'fe::IRenderer::ImportGlobalContext()'
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui

    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )
    ( try to apply all specializations once )
    ( provide logging macro to log current function automatically )

### Done
    specializations fixed
    seen something on the screen | RenderDoc can't open the program - needs to provide SSBO and UBO passing
    Slang import fixed
    an idea is written down
    ReflectedMaterialLayout --> ReflectedStructureLayout
    ReflectedPipelineLayout --> ReflectedDescriptorsLayout
    fe::OpenGLResourceManager::GetShaderBuffer() --> fe::OpenGLResourceManager::GetOrCreateShaderBuffer()
    fe::IRenderer::SetPerFrameLayout() added | fe::IRenderer::ImportGlobalContext() --> fe::IRenderer::SetPerFrameLayout()
    fe::OpenGLShaderDescriptor/fe::OpenGLShaderDescriptorRing added, OpenGLShaderBuffer removed

### Problem
    'fe::shader::ReflectedDescriptorsLayout' is used in pipeline logic ( fe::resource::ShaderProgram ) and only there.
    It's not like a big problem, but why shader program is a bunch of descriptors, when it should be a few entry points instead ?
    Maybe I have to add new resource 'fe::resource::Descriptors' to separate all of this logic

## 11.08.2026
### Goal
    fix specializations
    see something on the screen
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )
    ( provide std::expected<> in fe::ResourceManager and use it in all new modules )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( try to apply all specializations once )

### Done
    'fe::resource::ShaderFileData::full_path' for unique index provided
    trying to fix see something on the screen

### Problem
    YouTube

## 10.08.2026
### Goal
    ( think about providing std::expected<> in fe::ResourceManager ) 
    provide function to finally load shader source codes ( secondary loading )
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    specialization provided. Got error. Graphics in progress
    specialization done, but has problems

### Problem
    absolutely broken Slang API and lack of documentation

## 09.08.2026
### Goal
    ( think about providing std::expected<> in fe::ResourceManager ) 
    provide function to finally load shader source codes ( secondary loading )
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    in progress

### Problem
    -

## 08.08.2026
### Goal
    ( everything is dangling now. See end of RendererOpenGL.cpp to remember last idea )
    fix RenderGraph
    create pipeline cache for OpenGL
    separate 'fe::render_graph::ImageDesc'/'fe::render_graph::BufferDesc' and 'fe::render_graph::PipelineDesc'
    provide PSO creation
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    fe::render_graph::BindMaterial added
    fe::OpenGLResourceManager::GetOrCreatePipeline() done
    RenderGraph fixed. Errors logging in render passes provided

### Problem
    -

## 07.08.2026
### Goal
    remove fe::OpenGLMaterial and create fe::OpenGLPipeline instead
    fix RenderGraph
    create pipeline cache for OpenGL
    separate 'fe::render_graph::ImageDesc'/'fe::render_graph::BufferDesc' and 'fe::render_graph::PipelineDesc'
    provide PSO creation
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    fe::resource::ShaderProgram's and fe::resource::MaterialLayout's 'shader_file_data_ptr' setting bug fixed
    fe::OpenGLPipeline added

### Problem
    Feeling bad

## 06.08.2026
### Goal
    provide PSO creation
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    GPUTypes.hpp::render_graph logic rewritten
    fe::render_graph::CommandList aligment fixed
    buffers added
    RenderGraph's logic is dangling now

### Problem
    -

## 05.08.2026
### Goal
    provide PSO creation
    provide : per-frame, per-pass, per-object and per-draw bindings
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    YouTube video in progress

### Problem
    -

## 03.08.2026
### Goal
    create PipelineStateDesc
    provide PSO creation
    provide : per-frame, per-pass, per-object and per-draw bindings
    implement fe::IRenderer::CreateGPUResources() in fe::RendererOpenGL
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    ShaderReflectedData --> ShaderFileData
    PipelineStateDesc --> PipelineDesc

### Problem
    -

## 02.08.2026
### Goal
    create PipelineStateDesc
    provide : BindPipeline(), DrawIndexed(), per-frame, per-pass, per-object and per-draw bindings
    implement fe::IRenderer::CreateGPUResources() in fe::RendererOpenGL
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    bindPipeline and drawIndexed added

### Problem
    -

## 30.07.2026
### Goal
    implement fe::IRenderer::CreateGPUResources() in fe::RendererOpenGL
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    render_graph::image_desc_hash added
    fe::TransientPool ( fe::OpenGLResourceManager ) --> fe::RenderGraph ( Unified )
    fe::RenderGraph::createAllResources() --> fe::RenderGraph::translateRenderPasses()
    fe::RenderGraphCompileResult, fe::RenderGraphBindings and fe::RenderGraph::SetupResourceBindings() are added
    fe::IRenderer::CreateGPUResources() done
    fe::RenderGraph::setupVirtualIndices() done
    RenderGraph's "upper part" done
    gray screen done
    unused removed
    BeginRenderPass, EndRenderPass added
    framebuffers logic almost done
    RenderGraph done ( draw commands last )

### Problem
    -

## 29.07.2026
### Goal
    create fe::TransientPool for fe::RendererOpenGL
    implement resources' lifetime tracking
    implement fe::IRenderer::CreateGPUResources() in fe::RendererOpenGL
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    CommandList in progress
    fe::render_graph::CommandList::handle_all<>() added
    fe::TransientPool --> fe::OpenGLResourceManager
    fe::RenderGraph::calculateResourceLifetimes() done
    fe::OpenGLResourceManager::GetOrCreateImage() added
    fe::RenderGraph::Node --> fe::RenderGraph::CompiledRenderPass
    fe::render_graph::ImageBarrier::texture_index provided as union

### Problem
    -

## 28.07.2026
### Goal
    rewrite RenderGraph commands
    implement fe::IRenderer::CreateGPUResources() in fe::RendererOpenGL
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    RenderGraphCollector done
    fe::IRenderer::CreateGPUResources() added
    scripts fixed : Visual Studio 17 2022 -> Visual Studio 18 2026
    CommandList added

### Problem
    -

## 27.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    RenderPassHandle added. RenderGraph seems work well
    RenderGraphContext got render_data
    RenderGraphCollector added

### Problem
    -

## 26.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    fe::RenderGraph::Resource added
    fe::RenderGraph::Execute() added

### Problem
    34 degrees outside~

## 23.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    THIRD SEASON OF MUSHOKU TENSEI JUST RELEASED AT 04.07.2026!!!!!
        I don't know what I should watch first : Rick and Morty or Mushoku Tensei~
        And do I have to watch whole anime from the first part as a wanted to do this summer ?
    render_graph::CreateCommandList provided

### Problem
    JudeLow's Minecraft trap videos in YouTube

## 21.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    culling done

### Problem
    -

## 19.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    RenderGraph in progress
    Kahn's algorithm implemented
    RenderGraph::Compile() almost done

### Problem
    -

## 18.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )

### Done
    thinking about RenderGraph...
    RenderGraph integrated to Application

### Problem
    -

## 17.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    thinking about RenderGraph...
    hashed_string and fixed_hashed_string added
    render graph skeleton logic done

### Problem
    -

## 15.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    ShaderImporter done
    bug fixed : 'resource::resource_t' replaced 'typename' in template functions of resource management
    SlangParser done
    string.hpp added

### Problem
    -

## 14.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    understood how to get structures from Slang file via Slang Reflection API
    reflection in progress
    ShaderReflectedData changed

### Problem
    borken PCH : I have to wait 21 seconds every compilation

## 13.07.2026
### Goal
    create separate class to handle Slang
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    Trying to save Slang serialized data
    SlangParser added

### Problem
    Very hard to start and continue the work

## 12.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    ReflectedParameter --> ReflectedDescriptor

### Problem
    -

## 11.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    thinking about RenderGraph
    fe::resource::ShaderProgram reflected info moved to fe::shader::* in GPUTypes.hpp

### Problem
    -

## 09.07.2026
### Goal
    create render graph logic ( render passes )
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    thinking about RenderGraph

### Problem
    -

## 07.07.2026
### Goal
    allocate material buffer in 'fe::ResourceManager', using 'fe::Arena';
        allocate big SSBO ( AZDO ) in renderer for materials;
        see something on the screen
    make a video for YouTube, when see something on the screen
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    create render graph logic ( render passes )
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

    ( BDA for Vulkan | ByteAddressBuffer for OpenGL )
    ( use fe::Arena to store fe::resource::Material's buffers' data )

### Done
    shader buffers creation provided to OpenGL

### Problem
    -

## 02.07.2026
### Goal
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

### Done
    Slang reflection decompilations done
    Slang reflection in progress ( last settings : 'descriptor_type' for Resources, 'is_bindless' and 'array_size' )
    'descriptor_type' for Resources, 'is_bindless' and 'array_size' are fixed
    Slang reflection is done
    push constants' validation provided
    validation adding in progress

### Problem
    -

## 01.07.2026
### Goal
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

### Done
    Slang reflection in progress

### Problem
    -

## 30.06.2026
### Goal
    review materials system
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( provide string_pool and use std::string_view instead of always using std::string - helps to decrease allocations )

### Done
    fe::resource::ShaderProgram reviewed
    __cplusplus fixed

### Problem
    -

## 29.06.2026
### Goal
    review materials system
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    working on Slang reflection

### Problem
    -

## 25.06.2026
### Goal
    create buffers ( OpenGL/Vulkan ) via reflected information from the shader
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    -

### Problem
    completely disappointed in Slang.
        Maybe better write code in HLSL ( which I almost learned, learning Slang ) and use SPIR-V and SPIRV-Cross ?
    Vulkan backend still does not work ( maybe a mounth ) because of runtime error of VMA
    OpenGL backend does not work because of lack of buffers. Vulkan needs buffers too

## 24.06.2026
### Goal
    validate Slang reflection
    fix Vukan VMA error
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    Slang reflection is done
    Slang reflection validation provided

### Problem
    -

## 22.06.2026
### Goal
    rewrite Slang reflection
    fix Vukan VMA error
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    starting to understand Slang Reflection API

### Problem
    Slang Reflection API is got a bug

## 21.06.2026
### Goal
    do Slang reflection
    fix Vukan VMA error
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    Slang reflection fixed <-- ( 22.06.2026 ) who wrote this ?

### Problem
    -

## 20.06.2026
### Goal
    do Slang reflection
    fix Vukan VMA error
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    NOTE : your own code after Unreal Engine 4/5 feels much better
    trying to implement reflection

### Problem
    Some other project ( done today )

## 14.06.2026
### Goal
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    FAAAAHH sound works in VS2026 even without a specific extension.
        Maybe this IDE is not that bad I was thinking. But it's GUI is still awkward
    Provided FAAAHH sound for Windows critical error window and when build fails
    returned my code from the stash
    fe::resource::ShaderProgram::SourceCode is unified now

### Problem
    -

## 13.06.2026
### Goal
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    Slang shader compiling almost resolved

### Problem
    my IDE just broken, so, I have to switch my favourite VS2022 to this shity modern VS2026,
        because its compiler, v145, works, unlike v143, which just cracked after working with UE5

## 12.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    remove fe::resource::Shader. Create fe::resource::ShaderProgram instead
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    fe::VulkanResourceManager::createMesh() finally turned from 165 lines of code to only 6
    RVO bug fixed ( all 'return std::move(...)' removed )
    fe::createImage() added
    Vulkan mipmaps generating done. VulkanTexture creation finally added
    Slang added
    Slang integration in progress. ShaderCompiler and ShaderReflector removed
    fe::resource::Shader --> fe::resource::ShaderProgram. shader errors resolved

### Problem
    Slang shaders compilation

## 11.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VKTools.hpp : createBuffer(), runOneTimeCommands() and createDeviceLocalBuffer() are added

### Problem
    -

## 09.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate code
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    -

### Problem
    Russian language exam ( it is harder than C++ templates. I'm not even Russian! )

## 08.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate code
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VulkanRAII.hpp : template hell added

### Problem
    Russian language exam

## 07.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate code
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VMA submodule added
    VMA added
    fe::vk::Allocator added
    fe::RendererVulkan::m_Allocator added. VulkanRAII.hpp reviewed

### Problem
    -

## 04.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate code
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    remembered STBI using logic. It can be used for VMA as well

### Problem
    -

## 03.06.2026
### Goal
    provide tools to decrease Vulkan boilerplate code
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    provide debug tools with Dear ImGui
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VMA added

### Problem
    Vulkan boilerplate

## 02.06.2026
### Goal
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    Trying to create fe::VulkanTexture by fe::resource::Texture

### Problem
    Tired. I'll leave this for tomorrow

## 31.05.2026
### Goal
    provide texture's concept to Vulkan ( don't push to the shader, CPU only )
    chnage GLSL to Slang
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VulkanResourceManager reviewed like OpenGLResourceManager before
    VulkanTexture is not empty now

### Problem
    -

## 30.05.2026
### Goal
    provide textures
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    fe::resource::Material::Sampler added
    here done a lot of things that wasn't written

### Problem
    GL_ARB_bindless_texture is not allowed. Needs to be switched from GLSL to Slang

## 29.05.2026
### Goal
    provide textures
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( this all needs code review )

### Done
    fe::OpenGLMaterial removed ( unused abstraction layer ). Now fe::resource::Material --> fe::OpenGLShaderProgram/fe::VulkanMaterial
    textures almost done

### Problem
    -

## 28.05.2026
### Goal
    provide textures
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( this all needs code review )

### Done
    almost understood how it should work

### Problem
    -

## 26.05.2026
### Goal
    provide textures
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( this all needs code review )

### Done
    texture coords pushing provided for OpenGL
    texture coords pushing provided for Vulkan

### Problem
    -

## 24.05.2026
### Goal
    provide the same of OpenGL
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( this all needs code review )

### Done
    OpenGLShaderProgram changed
    lighting provided for OpenGL
    Shader.hpp/Shader.cpp removed

### Problem
    -

## 23.05.2026
### Goal
    provide vertex normals pushing to the shader ( it's in gLTF )
    provide shader with lighting
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )
    ( this all needs code review )

### Done
    normals provided. light provided

### Problem
    -

## 22.05.2026
### Goal
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    Suzanne added. Trying to fix window resizing

### Problem
    -

## 21.05.2026
### Goal
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    VulkanUniformBuffer, VulkanStorageBuffer --> VulkanShaderBuffer
    light data pushing provided

### Problem
    -

## 20.05.2026
### Goal
    provide RenderPacket
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    RenderPacket provided

### Problem
    -

## 19.05.2026
### Goal
    provide bindless rendering
    devide scene's and material's descriptor sets
    provide RenderPacket
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix window resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    features for bindless rendering has adding provided
    bindless descriptor set layout initialization configured
    shader reflection's got better
    devided scene's and material's descriptor sets

### Problem
    -

## 18.05.2026
### Goal
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

    provide RenderPacket :
    ```hpp
    struct RenderPacket {
        CameraData camera;
        std::vector<GPULight> visible_lights;
        std::vector<RenderCommand> draw_calls; 
    };
    
    class IRenderer {
    public:
        virtual void SubmitFrame(const RenderPacket& packet) = 0;
    };
    ```

### Done
    ( check stash )

### Problem
    -

## 17.05.2026
### Goal
    provide normals pushing to shader ( it's in gLTF )
    provide shader with lighting
    ( fix resizing for GL/VK )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

    provide RenderPacket :
    ```hpp
    struct RenderPacket {
        CameraData camera;
        std::vector<GPULight> visible_lights;
        std::vector<RenderCommand> draw_calls; 
    };
    
    class IRenderer {
    public:
        virtual void SubmitFrame(const RenderPacket& packet) = 0;
    };
    ```

### Done
    -

### Problem
    -

## 16.05.2026
### Goal
    provide sorting for OpenGL
    provide FrameData for Vulkan ( already done, just move it into a struct )
    create different materials

    ( rename 'model_index' in shader to 'instance_index' )
    ( do not create GPU resources if they're already created --> InitializeGPUResources() )

### Done
    sorting for OpenGL provided
    FrameData structure for Vulkan provided
    ResourceLookupTable removed ( unused idk )
    renamed 'model_index' in shader to 'instance_index'
    material overriding provided
    different materials created
    GL/VK choosing provided. Bugs fixed

### Problem
    -

## 16.05.2026
### Goal
    provide sorting for Vulkan/OpenGL
    provide FrameData ( already done, just move it into a struct )
    create different materials

### Done
    sorting for Vulkan provided

### Problem
    -

## 15.05.2026
### Goal
    provide sorting for Vulkan/OpenGL
    provide FrameData
    create different materials

### Done
    RenderSystem progressed
    adding ECS
    rendering done

### Problem
    -

## 14.05.2026
### Goal
    decide what I have to use : MeshProxy? How to create sorting
    provide sorting for Vulkan/OpenGL
    provide FrameData
    create different materials

### Done
    create RenderMeshEntry. Use only fe::pointer<fe::resource::Model> in fe::MeshComponent

### Problem
    -

## 13.05.2026
### Goal
    provide std::vector<DrawCommand> m_RenderQueue{} for RendererVulkan
    provide sorting for Vulkan/OpenGL
    provide FrameData
    create different materials

### Done
    m_RenderQueue provided. RendererSystem added. EnTT added

### Problem
    -

## 12.05.2026
### Goal
    provide materials for Vulkan
    provide FrameData

### Done
    ForrAI pet-project
    planning
    ( pipeline cache removed - keep in mind )
    VulkanMaterial added
    VulkanMaterial creation provided
    pipeline creation moved to materials - everything works correctly

### Problem
    -

## 03.05.2026
### Goal
    provide new GPU resource management for Vulkan
    provide materials for Vulkan

### Done
    new GPU resource manager provided for Vulkan

### Problem
    -

## 30.04.2026
### Goal
    provide new GPU resource management for Vulkan
    devide UBO/SSBO and push_constants in fe::resource::Material

### Done
    OpenGLResourceManager finalized
    OpenGL renderer fixed

### Problem
    -

## 26.04.2026
### Goal
    devide UBO/SSBO and push_constants in fe::resource::Material
    provide push_constants/uniforms for pushing indices to draw the models
    provide the same for Vulkan backend
    
    ( maybe you'll need to provide caching shader properties ( vertex and fragment ) in material )
    ( create a helper for gpu/cpu resource - it's unreal to manage )
    
    remove GPUResourceLookupTable and put some GPUHandle to the resource

### Done
    GPUResourceLookupTable has removed
    GPUHandle<> added
    IMPORT_INSTANCE -> IMPORTER_INSTANCE
    GPU resource management of OpenGL is rewrote

### Problem
    -

## 22.04.2026
### Goal
    devide UBO/SSBO and push_constants in fe::resource::Material
    provide push_constants/uniforms for pushing indices to draw the models
    provide the same for Vulkan backend
    
    ( maybe you'll need to provide caching shader properties ( vertex and fragment ) in material )
    ( create a helper for gpu/cpu resource - it's unreal to manage )
    
    remove GPUResourceLookupTable and put some GPUHandle to the resource

### Done
    -

### Problem
    -

## 19.04.2026
### Goal
    move UBO creating from Renderer to material or shader creating
    remove ShaderData from Renderer
    devide UBO/SSBO and push_constants in fe::resource::Material
    provide push_constants/uniforms for pushing indices to draw the models
    provide the same for Vulkan backend
    
    ( maybe you'll need to provide caching shader properties ( vertex and fragment ) in material )
    ( create a helper for gpu/cpu resource - it's unreal to manage )
    
    remove GPUResourceLookupTable and create ...

### Done
    removed UBO creating. using SSBO now
    scene data moved to renderer ( in right way )

### Problem
    -

## 18.04.2026
### Goal
    provide push_constants/uniforms for pushing indices to draw the models
    
### Done
    Saint-Petersburg-Tour-2026 : ~105GB of content

### Problem
    -

## 14.04.2026
### Goal
    provide OpenGL backend resources destroying ( create fe::gl::* )
    translate material from glm::vec3 color to std::vector<uint8_t> buffer
    provide push_constants/uniforms for pushing indices to draw the models
    
### Done
    RAII provided for OpenGL backend
    Material now using std::vector<uint8_t> buffer instead of glm::vec3

### Problem
    -

## 13.04.2026
### Goal
    provide OpenGL backend resources destroying ( create fe::gl::* )
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    provide textures to the material
    
### Done
    OpenGLShaderProgram now contains fe::gl::ShaderProgram as a proxy structure
    OpenGL Shader Program destroyed correctly
    RAII provided for OpenGL backend

### Problem
    Feel bad. Vomit

## 12.04.2026
### Goal
    provide OpenGL backend resources destroying ( create fe::gl::* )
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    provide textures to the material
    
### Done
    OpenGLRAII.hpp added

### Problem
    -

## 11.04.2026
### Goal
    add Engine/User folders
    create new system for PathManager
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    provide textures to the material
    
### Done
     Engine/User and Shared folders created

### Problem
    -

## 10.04.2026
### Goal
    create ShaderCompiler {
        write default shaders ( GLSL )
        add this : https://github.com/google/shaderc
        compile that shaders via the shaderc ( don't forget about defines )
        create something like 'ShaderReflector' to use it in ShaderImporter and ShaderCompiler
        ...
        provide GraphicsBackend to ResourceCreator
    }
    add Engine/User folders
    ( see something on the screen )
    provide 'official' creation of default materials
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    using reflected info from the shader, build parameters in the material and insert std::vector<char> or something
    provide textures to the material
    
### Done
     shaderc linking problem resolved
     ShaderReflector added
     ShaderImporter now uses ShaderReflector
     ResourceManagementContext added
     ShaderImporter now uses ShaderCompiler
     shader loading fixed
     seen something on the screen

### Problem
    -

## 09.04.2026
### Goal
    create ShaderCompiler {
        write default shaders ( GLSL )
        add this : https://github.com/google/shaderc
        compile that shaders via the shaderc ( don't forget about defines )
        create something like 'ShaderReflector' to use it in ShaderImporter and ShaderCompiler
        ...
    }

    ( see something on the screen )
    provide 'official' creation of default materials
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    using reflected info from the shader, build parameters in the material and insert std::vector<char> or something
    provide textures to the material
    
### Done
     ShaderCompiler added

### Problem
    Idk how to include shaderc. I'm using shaderc from VulkanSDK for now

## 08.04.2026
### Goal
    create ShaderCompiler
    ( see something on the screen )
    provide 'official' creation of default materials
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    using reflected info from the shader, build parameters in the material and insert std::vector<char> or something
    provide textures to the material
    
### Done
     -

### Problem
    Got ill

## 07.04.2026
### Goal
    create ShaderCompiler
    ( see something on the screen )
    provide 'official' creation of default materials
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    using reflected info from the shader, build parameters in the material and insert std::vector<char> or something
    provide textures to the material
    
### Done
     -

### Problem
    Got ill

## 04.04.2026
### Goal
    night of 03.04.2026 :
    Create fe::resource::Material structure with only glm::vec3 color
    Provide material importing
    Provide material creation in backend
    Provide material using ( push its parameter to the shader )
    ( shader are loaded in the graphics backend like before. Only OpenGL for now )
    day of 04.04.2026 :
    move shaders into material ( loading logic )
    provide 'official' creation of default materials
    provide OpenGL backend resources destroying
    ( think about how and where create shader's UBOs )
    ( to use model id you can check the shader for name like 'model_id' while reflecting )
    ( maybe make warnings if Vulkan backend gets a shader with single uniforms or if OpenGL one gets a shader with push_constants )
    using reflected info from the shader, build parameters in the material and insert std::vector<char> or something
    provide textures to the material
    
### Done
    fe::IRenderer::createDefaultMaterials() removed
    fe::resource::Material with glm::vec3 color added
    material 'importing' provided ( I can't make the real importing for now )
    material creation in backend provided
    material using provided ( the code is really messed up )
     
### Problem
    Got ill

## 02.04.2026
### Goal
    Redesign resource management : extension dependent --> type dependent
    Create default material for gLTF
    remove IShader
    Create new Shader class for OpenGL
    Add UBO ( and SSBO ) for Camera and other scene data

### Done
    fe::ResourceManager now uses full paths instead of relative
    Resource Management logic got better. Material logic now can be made. Some bugs fixed
    fe::pointer::m_generation now initializes as std::numeric_limits<handle_t>::max() like fe::pointer::m_index. added operator! for fe::pointer<>
    default gltf material created
    IShader removed
    fe::pointer operator! -> fe::pointer operator bool

### Problem
    Got ill

## 01.04.2026
### Goal
    Create fe::resource::Shader containing the source
    Provide shader reflection via SPRV-Reflect and fill up fe::resource::Material with it
    Provide fe::resource::Material saving with ResourceCreator
    Provide unified material importing aka MaterialImporter
    Add UBO ( and SSBO ) for Camera and other scene data

### Done
    -

### Problem
    Got ill

## 31.03.2026
### Goal
    Create fe::resource::Shader containing the source
    Provide shader reflection via SPRV-Reflect and fill up fe::resource::Material with it
    Provide fe::resource::Material saving with ResourceCreator
    Provide unified material importing aka MaterialImporter
    Add UBO ( and SSBO ) for Camera and other scene data

### Done
    Importers now return a value
    Shader update
    ShaderImporter added
    ShaderImporter done
    Files\\Shaders -> Files\\Resources\\Shaders
    Shaders properties are loading

### Problem
    Sleep debt

## 30.03.2026
### Goal
    Create fe::resource::Shader containing the source
    Provide shader reflection via SPRV-Reflect and fill up fe::resource::Material with it
    Provide fe::resource::Material saving with ResourceCreator
    Provide unified material importing aka MaterialImporter
    Add UBO ( and SSBO ) for Camera and other scene data

### Done
    -

### Problem
    -

## 29.03.2026
### Goal
    Provide shader reflection via SPRV-Reflect and fill up fe::resource::Material with it
    Provide fe::resource::Material saving with ResourceCreator
    Provide unified material importing aka MaterialImporter
    Add UBO ( and SSBO ) for Camera and other scene data

### Done
    I finally got my Sony Camera ZV-E10 - I'm gonna be a bloger! or vloger, idk

### Problem
    Time management

## 28.03.2026
### Goal
    Provide unified material importing aka MaterialImporter
    Create ResourceCreator and material creation in it
    Create GUID for resources
    Remove ShaderImporter
    Create shader reflection and unified material for it
    Add UBO ( and SSBO ) for Camera and other scene data

    ```hpp
    struct FORR_API Material {
    public:
        struct FORR_API Property {
        public:
            enum class Type {
                FLOAT,
                INT
                // ...
            };

            uint32_t offset{};
            uint32_t size{};
            uint32_t count{};
            Type     type{};

            Property()  = default;
            ~Property() = default;
        };

        std::unordered_map<std::string, Property> properties{};
        std::vector<uint8_t>                      buffer{};


        Material()  = default;
        ~Material() = default;

        FORR_RESOURCE_BODY(Material)
    };
    ```

### Done
    came up with extension name : .forr_<type>. ".forr_meta", ".forr_material"
    MaterialImporter added
    ResourceCreator added
    fe::PathManager::getMetadataExtension() and fe::PathManager::getMaterialExtension() are added
    trying to add fe::ResourceCreator::createMaterial()
    GUID added
    SPIRV-Reflect added
    ShaderImporter removed

### Problem
    I don't want to create any serialization till C++26

## 27.03.2026
### Goal
    Create fe::resource::Shader and maybe use PIMPL in it
    Create shader reflection and unified material for it
    Provide unified material importing aka MaterialImporter
    Add UBO ( or SSBO ) for Camera and other scene data

    ```cpp
    namespace fe::resource {
        struct Material {
        public:
            enum class PropertyType {
                // ...
            };

            struct Property {
            public:
                size_t       offset{};
                size_t       size{};
                PropertyType type{};

                Property()  = default;
                ~Property() = default;
            };

            void set_float(std::string name, float value) { // logic ( this mustn't be here. it's POD )
                auto& prop = properties[name];
                memcpy(buffer.data() + prop.offset, &value, sizeof(float));
            }

            std::unordered_map<std::string, Property> properties{};
            std::vector<uint8_t>                      buffer{};
            IShader*                                  linked_shader_ptr{};

            Material()  = default;
            ~Material() = default;

            FORR_RESOURCE_BODY(Material)
        };
    } // namespace fe::resource
    ```

### Done
    the first day being 16
    fe::resource::Material structure changed
    fe::resource::Shader added
    ShaderImporter added
    trying to provide Shader for OpenGL

### Problem
    I don't know how to organize shaders

## 26.03.2026
### Goal
    Create shader reflection and unified material for it
    Add UBO ( or SSBO ) for Camera and other scene data

    ```cpp
    namespace fe::resource {
        struct Material {
        public:
            enum class PropertyType {
                // ...
            };

            struct Property {
            public:
                size_t       offset{};
                size_t       size{};
                PropertyType type{};

                Property()  = default;
                ~Property() = default;
            };

            void set_float(std::string name, float value) { // logic
                auto& prop = properties[name];
                memcpy(buffer.data() + prop.offset, &value, sizeof(float));
            }

            std::unordered_map<std::string, Property> properties;
            std::vector<uint8_t>                      buffer;
            fe::pointer<IShader>                      linked_shader{};

            Material()  = default;
            ~Material() = default;

            FORR_RESOURCE_BODY(Material)
        };
    } // namespace fe::resource
    ```

### Done
    Happy Birthday to me !!

### Problem
    -

## 23.03.2026
### Goal
    -

### Done
    "Not now, but" moved to not-now-but.md

### Problem
    -

## 25.03.2026
### Goal
    Add fe::GraphicsBackend to fe::ShaderDesc
    Create models matrices storing and passing to the shader.
        Push models matrices in fe::IRenderer::EndFrame() and push model id while drawing ( push_constants or glUniform1i )

### Done
    fe::GraphicsBackend added to fe::ShaderDesc
    Model matrices pushing provided to RendererOpenGL. Without abstractions yet

### Problem
    I don't understand how I supposed to use IShader.
    I don't think that I will directly call it from the application.
    In the application I most likely will use fe::Material or something like that

## 23.03.2026
### Goal
    -

### Done
    "Not now, but" moved to not-now-but.md

### Problem
    -

## 22.03.2026
### Goal
    Create minimal IShader class and create different shaders for Vulkan and OpenGL

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui
    - create own extension to cache model parts and unload the model from RAM to disc and load it again when needs
    - maybe move this "Not now, but" to other file ?

### Done
    IShader added
    ShaderOpenGL added

### Problem
    -

## 21.03.2026
### Goal
    Rewrite OpenGL renderer architecture
    Add push_constant
    Add Dear ImGui

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    OpenGLResourceManagement folder created
    ResourceLookupTable -> GPUResourceLookupTable
    OpenGL drawing with new architecture done
    OpenGL VSync bug fixed
    push_constants added for Vulkan

### Problem
    -

## 20.03.2026
### Goal
    Rewrite VulkanPrimitive ( OpenGLPrimitive )
    Add push_constant
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    Trying to review
    gTLF, unified logic and Vulkan types are reviewed
    ResourceLookupTable created. VulkanResourceCreator created
    VulkanResourceStorage added
    VulkanResourceManagement folder added
    class VulkanResourceStorage -> struct VulkanResourceStorage. VulkanResourceManager::CreateResource() -> VulkanResourceManager::Create*()
    ResourceLookupTable done. But idk is it works or no cuz freaking VS 2022 don't wonna work on freaking i9-14900K with 64GB RAM
    VulkanResourceImporter -> VulkanResourceCreator
    new architecture almost provided for Vulkan
    new architecture's declaration is almost done
    VulkanResourceManager::CreateResource() unified
    gpu resource manager is done for Vulkan. Texture.hpp ( OpenGL ) removed
    the model is drawn with new architecture on Vulkan

### Problem
    -

## 19.03.2026
### Goal
    Rewrite VulkanPrimitive ( OpenGLPrimitive )
    Add push_constant
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    -

### Problem
    YouTube, Instagram, sleeping

## 18.03.2026
### Goal
    Rewrite VulkanPrimitive ( OpenGLPrimitive )
    Add push_constant
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    Put some TODOs

### Problem
    -

## 17.03.2026
### Goal
    Add push_constant
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    -

### Problem
    Lack of sleep

## 15.03.2026
### Goal
    ...
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - create Shader class for both backends. When the project will be able to be "compiled", 
        that Shader class should compile all shader files. Now I'm tired to compile shaders manually.
        Maybe create IShader that will compile shader files and ShaderVulkan/ShaderOpenGL, 
        that will create needed specific objects for backends
    - add textures
    - add Dear ImGui

### Done
    Clear color ability synchronized for all backends
    Model.hpp removed
    m_ImageIndex added. Vulkan error messages fixed
    second DrawMeshCommand added
    multiple objects added. Uniforms work with OpenGL but bugs with Vulkan
    multiple objects provided ( very bad code but it works )

### Problem
    -

## 14.03.2026
### Goal
    Create ECS component preview ( MeshComponent )
    Add DrawMeshCommand structure ( more information below )
    Add BeginFrame()/EndFrame() to IRenderer
    Review gpu resource manager's architecture

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - review GPU resource manager's architecture. It's confusing

    Maybe remove fe::resource:: namespace ?

    ```hpp
    struct SoundComponent {
    public:
        fe::pointer<resource::Sound> sound_id{};

        SoundComponent() = default;
        ~SoundComponent() = default;
    };

    struct MeshComponent {
    public:
        fe::pointer<resource::Mesh> mesh_id{}; // but there is no Mesh in fe::resource::

        MeshComponent() = default;
        ~MeshComponent() = default;
    };

    struct MeshHandle {
    public:
        fe::pointer<resource::Model> model_id{}; // + provide MeshHandle using to Resource Management ( both, CPU and GPU )
        uint32_t mesh_id{};

        MeshHandle() = default;
        ~MeshHandle() = default;
    };

    ///

    struct ScriptComponent {
    public:
        fe::pointer<resource::Script> script_id{}; // make script as a resource is a good idea, instead of using std::unique_ptr in DOD ECS

        ScriptComponent() = default;
        ~ScriptComponent() = default;
    };

    ///

    struct DrawMeshCommand { // add this thing for rendering
    public:
        fe::pointer<resource::Model> model{};
        uint32_t mesh_index = ~0; // ~0 means that renderer has to draw all meshes
    
        glm::mat4 transform{};

        DrawMeshCommand() = default;
        ~DrawMeshCommand() = default;
    };
    ```

### Done
    MeshComponent created
    Textures/Materials logic changed
    DrawMeshCommand provided
    GLTFImportContext added
    BeginFrame()/EndFrame() added

### Problem
    -

---

## 11.03.2026
### Goal
    Provide model loading to Vulkan
    Make camera movable
    ...

    Not now, but :
    - provide event system for platform
    - provide project "compiling" ( speed up )
    - speed up gLTF loading
    - review GPU resource manager's architecture. It's confusing

### Done
    Camera can move ( only showcase, works bad. 
        This needs to be done by the event system for platform )
    VKTypes.hpp -> VKRAII.hpp
    VKStructures.hpp -> VulkanTypes.hpp
    VKRAII.hpp -> VulkanRAII.hpp
    VulkanResourceManager configured
    bug fixed
    VulkanResourceManager done ( the model is blinking but it's drawing )
    Blinking fixed

### Problem
    -

---

## 10.03.2026
### Goal
    Make a CPU -> GPU model draw ( throw-in )
    Speed up gLTF loading
    Make camera movable
    ...

    Not now, but :
    - provide event system for platform
    - project "compiling"

### Done
    Model loading ( tinygltf -> Unified ) done without textures and materials
    OpenGL fix
    Model loaded correctly
    fe::pointer::packed() and fe::pointer::unpack() added
    almost done but it's crashing, I don't know why
    fixing the bug ( in progress )
    the bug fixed. do NEVER unbind EBO before unbinding VAO. EBO MUST BE UNBOUND ONLY AFTER VAO
     
### Problem
    -

---

## 09.03.2026
### Goal
    Create CPU primitive
    Create GPU primitive ( OpenGL )
    Make a CPU -> GPU model draw ( throw-in ) 
    ...
    Make camera movable

    Not now, but :
    - provide event system for platform

### Done
    Material added. Including problem - that's almost only thing I hate in C++
    Model added
    some fixes
    I have to include GLM to ForrGame
    it worked. Now there is a way to create GPU resources
    GPUResourceManager -> OpenGLResourceManager
    If the name in front of the word ( "OpenGL"ResourceManager ), when there is no interface ( no IResourceManager ),
        otherwise, if the name in back of the word ( Renderer"OpenGL" ), when there is an interface ( IRenderer )
    CPU/GPU Texture created
    CPU Primitive created
    MeshID removed
    fe::typed_pointer_storage::for_each became better
    VertexBuffers.hpp/cpp are removed
    Model loading from CPU to GPU done I guess
    "TODO : Create MeshImporter" added
    TextureImporter added
    StoreResource() -> ImportResource()
    GLTFImpoter added ( in progress )
    ResourceStorage::CreateResource() added
    typed_pointer_storage::create() improved
    tinygltf -> Unified for texture is done

### Problem
    -

---

## 08.03.2026
### Goal
    ...
    Load a gLTF module
    Make camera movable

    Not now, but :
    - provide event system for platform

### Done
    Happy Women's Day
    Bug fixed. Start point configured
    Prepared for model drawing
    tinygltf added
    bug fixed
    model drawn

    Found right now. You can do this :
    ```hpp
    template <template <typename> class C>
    struct Wrapper {};
    ```

### Problem
    -

---

## 07.03.2026
### Goal
    Add STB Image
    Load a texture with ResourceImporter
    UploadResource() -> StoreResource()
    ...
    Load a gLTF module
    Make camera movable

    Not now, but :
    - provide event system for platform

### Done
    UploadResource() -> StoreResource()
    STB Image added
    .clang-format-ignore added
    GetResource() added
    Texture adding added
    SetupGPUResources() -> CreateGPUResources()

    Found right now. You can do this :
    ```hpp
    template <template <typename> class C>
    struct Wrapper {};
    ```

### Problem
    -

---

## 06.03.2026
### Goal
    Load a gLTF module
    Make camera movable
    
    Not now, but :
    - provide event system for platform

    Provide DOD Resource Management System

### Done
    mutex removed from fe::typed_pointer_storage for now
    ResourceManager created
    fe::resource:: provided
    fe::resource::Texture and fe::resource::TextureMeta provided
    ResourceImporter created
    ResourceStorage created
    FORR_NODISCARDs added in pointer.hpp

### Problem
    School, lack of sleep

---

## 29.02.2026
### Goal
    Create Vulkan GPUResourceManager like in RendererOpenGL
    Load a gLTF module
    Make camera movable
    
    Not now, but :
    - provide event system for platform
    - remove errors when quit the application
    - remove errors when minimize the window ( will be done when provide platform system )

### Done
    VulkanResourceManager created
    RendererVulkan::VKRender() -> RendererVulkan::VKDraw()
    RendererVulkan::InitializeVertexBuffer() removed
    Triangle drawn
    VulkanResourceManager done
    erros when quit the application removed
    glFinish() calling added
    Shaders updated
    importing RenderMode and RenderIndexType
    Camera.hpp/Camera.cpp paths fixed
    Camera.hpp/Camera.cpp paths fixed ( again )
    GPUTypes.hpp now in Include/Forr/Graphics
    model dependencies imported except of Texture and Material

### Problem
    -

---

## 28.02.2026
### Goal
    Create VertexBuffer ( 1/2 )
	Create UniformBuffers
	Create DescriptorSetLayout
	Create DescriptorPool
	Create DescriptorSets
	Create Pipeline
    Create Camera
    Create RendererVulkan::windowResize()
    Create RendererVulkan::VKRender()
    ...
    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

### Done
    vertex buffer ( index buffer ) done
    warning fixes
    queue submiting added ( was forgotten )
    ShaderData added to GPUTypes.hpp
    uniform buffers done
	descriptor set layout done
	descriptor pool done
	descriptor sets done
    VKGetQueueFamilyInfos() -> getQueueFamilyInfos()
    createShaderModule() created
    pipeline done
    Camera done
    InitializeCamera() added
    InitializeVulkan() -> InitializeBase()
    InitializeCamera() -> configureCamera()
    RendererVulkan::resizeWindow() added
    RendererVulkan::VKRender() added
    bug fixed

### Problem
    -

---

## 27.02.2026
### Goal
    Create RenderPass
	Create PipelineCache
	Create FrameBuffers
    Create VertexBuffer
	Create UniformBuffers
	Create DescriptorSetLayout
	Create DescriptorPool
	Create DescriptorSets
	Create Pipeline
    ...
    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

    Example of VertexBuffer :
    ```cpp
    struct VertexBuffer {
        fe::vk::Buffer buffer;
        fe::vk::DeviceMemory memory;
        VkDeviceSize size{};
        void* mapped{};
    };
    ```

### Done
    fe::Image -> fe::VulkanImage
    render pass done
    little fix
    unnecessary methods for swapchain creation removed
    pipeline cache done
    framebuffers done
    vertex buffer ( index buffer remaining )

    Remaining :
    - VertexBuffer ( 1/2 )
	- UniformBuffers
	- DescriptorSetLayout
	- DescriptorPool
	- DescriptorSets
	- Pipeline

### Problem
    -

---

## 26.02.2026
### Goal
    Work with Swaphchain
    Create Pipeline
    Create ...

    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

    Example of VertexBuffer :
    ```cpp
    struct VertexBuffer {
        fe::vk::Buffer buffer;
        fe::vk::DeviceMemory memory;
        VkDeviceSize size{};
        void* mapped{};
    };
    ```

    Provide command buffers creation
    Create synchronization primitives
    Setup depth/stencil format

### Done
    Command buffers created
    Synchronization primitives created
    depth/stencil setting up done
    name cases fixed
    VKStructures.hpp added
    getMemoryType() added
    InitializeDepthStencil() done

### Problem
    -

---

## 25.02.2026
### Goal
    Work with Swaphchain
    Create Pipeline
    Create ...

    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

    Example of VertexBuffer :
    ```cpp
    struct VertexBuffer {
        fe::vk::Buffer buffer;
        fe::vk::DeviceMemory memory;
        VkDeviceSize size{};
        void* mapped{};
    };
    ```

### Done
    -

### Problem
    -

---

## 24.02.2026
### Goal
    Create Swaphchain
    Create Pipeline
    Create ...

    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

    Example of VertexBuffer :
    ```cpp
    struct VertexBuffer {
        fe::vk::Buffer buffer;
        fe::vk::DeviceMemory memory;
        VkDeviceSize size{};
        void* mapped{};
    };
    ```

### Done
    VulkanSwapchain created
    VulkanSwapchain lifecycle done, all that's left is logic
    CommandBuffers in progress ( added )

### Problem
    -

---

## 23.02.2026
### Goal
    Create VulkanSwapchain
    Create VulkanDevice

    Draw a triangle
    Create Vulkan GPUResourceManager like in RendererOpenGL

    13:04 - next step :
    - get queues
    - create VulkanSwapchain
    - create surface
    - ...

### Done
    argv -> args in vk::ApplicationDesc
    VulkanContext updated
    Added : 
    - VKGetQueueFamilyProperties()
    - VKGetSupportedExtensions()
    - VKSetupQueueFamilies();
    - VKCreateDevice() ( in progress )
    - VKCreateCommandPool() ( in progress )
    VKTools.hpp added
    VKGetQueueFamilyProperties() -> VKSetupQueueFamilyProperties()
    VKGetSupportedExtensions() -> VKSetupSupportedExtensions()
    VKSetupQueueFamilies() -> VKGetQueueFamilyInfos()
    VKCreateDevice() done
    VKCreateCommandPool() done
    getQueueFamilyIndex() now static
    VKCreateInstance2() created
    VKCreateInstance() replaced
    little fixes provided
    bug fixed
    VKSetupQueues() done
    VulkanSwapchain created ( but is it really needed ? )
    VKCreateSurface() done
    VKSetupSurfaceColorFormat() done
    VKSetupQueueNodeIndex() done
    VKCreateSwapchain() created
    GLFW window monitors resolved ( added new logic )
    Fullscreen mode added
    VSync added

### Problem
    -

---


## 22.02.2026
### Goal
    Think about Vulkan architecture
    Devide Vulkan initialization by functions

    Read article : https://habr.com/ru/articles/992894/

    Create VulkanDevice ( progress )
    Create VulkanSwapchain

### Done
    Deviding Vulkan code in progress
    fe::vk::create_and_wrap() removed
    mini debug messanger added
    GLFW a little bit limited
    Application name added
    m_Desc -> m_Description ( I always prefer full names )
    Worked with Vulkan architecture ( still in progress )
    fe::vk::DeviceMemory added
    VulkanContext updated
    VulkanContext updated again
    MeshID updated
    VulkanContext.hpp added

### Problem
    The article uses too modern C++ and VkHpp
    While copying code from Sascha Willems Vulkan Examples ( MIT License ) ( www.saschawillems.de )
        I realized, that there are too many Vulkan Tools.
        For example : vks::initializers::* or like in general, all vks::*.
        Some vks::Buffer but I have different system. My fe::vk::Buffer is like ::vk::UniqueBuffer.
        So, I guess for now I will just try to consolidate the architecture

---

## 21.02.2026
### Goal
    Consolidate the 2 month plan
    Think about Vulkan architecture

### Done
    2 month plan consolidated

### Problem
    -

---

## 20.02.2026
### Goal
    Consolidate the 2 month plan
    Think about Vulkan architecture

### Done
    -

### Problem
    Skipped data

---

## 19.02.2026
### Goal
    Consolidate the 2 month plan
    Think about Vulkan architecture

### Done
    -

### Problem
    I am very tired. I will do it tomorrow

---

## 18.02.2026
### Goal
    Consolidate the 2 month plan
    Think about Vulkan architecture

    VulkanDevice - is a class, where I put physical and logical devices
        and some helper functions. I'll try to create it.

### Done
    VulkanDevice started. Initialize() added

### Problem
    I've got MS Visual Studio 2026 in my .sln file.
    I specifically created the project on old 2022th version,
        because 2026th version is shit right now.
    Clang-Tidy from Clang Power Tools does not work.
    GUI is inconvenience, Microsoft didn't fix it.
    I wrote them about inconvenience GUI using the newest version of 2026th VS,
        so they told me that this is already fixed and gave me link to other's message.
    So, if I write you about the problem on the newest version, maybe that means that you
        didn't fix the problem or fixed it badly?
    Anyway, I didn't tell about it. I will better wait till this 2026th version will become useful.
    It's like CS2. CS:GO was much better, CS:GO was that game I so much liked. But people say,
        that CS:GO on release is also was hated like CS2 on release. And I trust it. I wish the time,
        when CS2 will become that very game.

    But Microsoft is not Valve and Visual Studio Installer is not Steam, 
        also like MS Visual Studio is not Counter-Strike.
    So, I can use whatever version I want. And I will use MS Visual Studio 2022.
    But today I'll try MS Visual Studio 2026, maybe I'll like it.

---

## 17.02.2026
### Goal
    Consolidate the 2 month plan
    Consolidate Vulkan architecture
    Use Sascha Willems Vulkan Examples to build the architecture

    Just separate Vulkan initialization by different methods for now
    
    Add temp classes
    - VKRenderer
    - VKSwapchain
    - VKBuffer
    - VKDevice

    Think about Vulkan architecture

### Done
    VKRenderer added
    VKSwapchain added
    VKBuffer added
    VKDevice added
    VKInitializers added

### Problem
    I don't know how to make Vulkan architecture, I am tired

---

## 16.02.2026
### Goal
    Consolidate the 2 month plan
    Consolidate Vulkan architecture
    
    
### Done
    -

### Problem
    -

---

## 15.02.2026
### Goal
    Consolidate the 2 month plan
    Create Vulkan architecture

    Handles needs for :
    - Instance
    - Device
    - SurfaceKHR
    - SwapchainKHR
    - Buffer
    - Image
    - ImageView
    - Sampler
    - ShaderModule
    - RenderPass
    - Framebuffer
    - Pipeline
    - PipelineLayout
    - DescriptorSetLayout
    - DescriptorPool
    - CommandPool
    - Fence
    - Semaphore
    - Event
    
### Done
    Trying to add Vulkan types

    Handles done for :
    - all

    fe::vk::create_and_wrap() added

### Problem
    -

---

## 14.02.2026
### Goal
    Consolidate the 2 month plan
    Create Vulkan triangle
### Done
    Vulkan window successfully created
    Vulkan triangle done
### Problem
    -

---

## 13.02.2026
### Goal
    Consolidate the 2 month plan
    Create Renderer aka Graphics
### Done
    Initialize()s removed
    Renderer creating
    OpenGL context created
    Glad added ( nothing in External, yeah, idk,
        README says that I have to just download it by zip, so I did it )
    GLM added
    Triangle added, but no Shader yet
    PathManager added
    Shader added ( using legacy code )
    Triagnle done
    Vulkan added
### Problem
    -

---

## 12.02.2026
### Goal
    Create platform system
    Create GLFW window
    Consolidate the 2 month plan
### Done
    Platform system created
    Colorful logging returned
    GLFW window created
### Problem
    -

---

## 11.02.2026
### Goal
    Create ForrEditor
    Create ForrGame
    Add Core
    Create window
    Create Application Layers
    Create long-time plan. At least for 2 months
### Done
    Switched progress.md; Now the older days are at the bottom
        and the newer ones are at the top
    ILayer added
    Core added
    attributes.hpp updated
    IPlatformSystem created
    IWindow created
    ForrEditor created
    ForrGame created
    Application layers created
    Working on 2 month plan
### Problem
    -

---

## 10.02.2026
### Goal
    Create first project and class : ForrPlayer and Application
### Done
    Project and class are created.  
### Problem
    -

---

## 07.02.2026
### Goal
    Delete all code. Recreate the project
### Done
    -
### Problem
    -

---

## 06.02.2026
### Goal
    Add modular namespaces
    Create Forr.Shared
    Add Forr.Shared to README.md
    Unload or remove unused projects for now
    Remove services
    Create Window class, which will ask Forr.Platform to create GLFW window 
### Done
    Modular namespaces added
    Forr.Shared added
    Unused projects removed
    README.md updated
    Services removed
    Window created
### Problem
    -

---

## 05.02.2026
### Goal
    Add modular namespaces
### Done
    -
### Problem
    Got ill. Fell asleep

---

## 04.02.2026
### Goal
    Create GLFW window in Forr.Platform
    Configure relationship between Forr.Platform, Forr.Engine and Forr.Editor
### Done
    GLFW added
### Problem
    -

---

## 03.02.2026
### Goal
    Configure Forr.Core
    Add attributes.hpp and custom_allocators.hpp etc
    Setup file handler
### Done
    Forr.Core configured
    attributes.hpp, custom_allocators.hpp, logging.hpp/cpp and pointer.hpp are added
    Handler recreated
    + colorful logging
    + DLL linking
    + Forr.Core refers configured
### Problem
    -

---