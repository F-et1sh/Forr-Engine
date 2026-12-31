/*===============================================

    Forr Engine

    File : RendererVulkanGL.hpp
    Role : Vulkan Renderer implementation

    Copyright (C) 2026 Farrah
    SPDX-License-Identifier: MIT

===============================================*/

#pragma once
#include <array>
#include "Forr/Graphics/IRenderer.hpp"

#define VK_NO_PROTOTYPES
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "Volk/volk.h"

#include "Forr/Graphics/GPUTypes.hpp"
#include "VulkanRAII.hpp"

#include "VulkanContext.hpp"
#include "VulkanSwapchain.hpp"
#include "VKTools.hpp"
#include "VulkanTypes.hpp"

namespace fe {
    class RendererVulkan : public IRenderer {
    public:
        RendererVulkan(const RendererDesc& desc,
                       IPlatformSystem&    platform_system,
                       WindowHandle        primary_window_handle,
                       ResourceManager&    resource_manager);
        ~RendererVulkan() override;

        void StartShadowPassTemp() override;
        void EndShadowPassTemp() override;

        FORR_NODISCARD RenderGraphBindings CreateRenderGraphResources(const RenderGraphCompileResult& compile_result) override;

        FORR_NODISCARD std::expected<graphics::ParameterHandle, graphics::ParameterCreationErrors> CreateParameter(const graphics::ParameterDesc& parameter_desc) override;
        void                                                                                       BindParameter(graphics::ParameterHandle parameter_id) override;
        void                                                                                       WriteParameter(graphics::ParameterHandle parameter_id, std::span<const std::byte> data) override;
        void                                                                                       DestroyParameter(graphics::ParameterHandle parameter_id) override;

        FORR_NODISCARD std::expected<graphics::PipelineHandle, graphics::PipelineCreationErrors> CreatePipeline(const graphics::PipelineDesc& pipeline_desc) override;
        void                                                                                     BindPipeline(graphics::PipelineHandle pipeline_id) override;
        void                                                                                     DestroyPipeline(graphics::PipelineHandle pipeline_id) override;

        void BindTextures(std::span<const fe::TextureBindingRequest> texture_binding_requests,
                          graphics::ParameterHandle                  texture_metadata_parameter_handle) override;

        FORR_NODISCARD uint32_t GetOrCreateTextureMetadataID(fe::pointer<resource::Texture> texture_handle) override;
        FORR_NODISCARD uint32_t GetOrCreateSamplerID(fe::SamplerState sampler_state) override;

        void BeginFrame() override;
        void HandleRenderCommands(const render_graph::CommandList& render_command_list) override;
        void EndFrame() override;

        void InitializeGPUResources() override;

        FORR_NODISCARD GraphicsBackend GetCurrentGraphicsBackend() override { return GraphicsBackend::Vulkan; }

    private: // Vulkan initialization queue
        // Create Vulkan base :
        // - volk
        // - vulkan instance
        // - debug messanger
        // - vulkan physical device
        // - setup supported depth/stencil format
        void InitializeBase();

        // Create Vulkan logical device :
        // - queue families
        // - extensions
        // - features
        // - logical device
        // - command pool
        // - queues
        void InitializeDevice();

        // Initialize Vulkan Memory Allocator ( VMA )
        // - create allocator
        void InitializeAllocator();

        // Create Vulkan swapchain :
        // - create surface
        // - create swapchain
        void InitializeSwapchain();

        // Create Vulkan command buffers :
        // - create command buffers
        void InitializeCommandBuffers();

        // Create Vulkan synchronization primitives :
        // - create fences
        // - create present complete semaphores
        // - create render complete semaphores
        void InitializeSynchronizationPrimitives();

        // Create Vulkan depth/stencil :
        // - create image
        // - create device memory
        // - create image view
        void InitializeDepthStencil();

        // Create Vulkan render pass :
        // - do nothing if dynamic renderer enabled ( VulkanContext::use_dynamic_rendering )
        // - create render pass
        void InitializeRenderPass();

        // Create Vulkan framebuffers :
        // - do nothing if dynamic renderer enabled ( VulkanContext::use_dynamic_rendering )
        // - create framebuffers
        void InitializeFramebuffers();

        // Create Vulkan storage buffer :
        // - create storage buffer
        void InitializeStorageBuffers();

        // Create Vulkan descriptor objects
        // - create descriptor set layout
        // - create descriptor pool
        // - create descriptor sets
        void InitializeDescriptors();

    private: // Vulkan step-by-step initialization functions
        void VKCreateInstance();
        void VKChoosePhysicalDevice();
        void VKSetupDepthStencilFormat();
        void VKSetupFeatures();
        void VKSetupQueueFamilyProperties();
        void VKSetupSupportedExtensions();
        void VKCreateDevice(bool use_swapchain = true, VkQueueFlags requested_queue_types = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT);
        void VKCreateCommandPool(VkCommandPoolCreateFlags create_flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT);
        void VKSetupQueues();
        void VKSetupDescriptorSetLayout();
        void VKSetupDescriptorPool();
        void VKSetupDescriptorSets();

    private: // Vulkan helper functions
        // get queue family infos for logical device creation and setup m_Context.queue_family_indices
        std::vector<VkDeviceQueueCreateInfo> getQueueFamilyInfos(bool use_swapchain = true, VkQueueFlags requested_queue_types = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT);

    private: // static functions
        static VKAPI_ATTR VkBool32 VKAPI_CALL debugUtilsMessageCallback(VkDebugUtilsMessageSeverityFlagBitsEXT      message_severity,
                                                                        VkDebugUtilsMessageTypeFlagsEXT             message_type,
                                                                        const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
                                                                        void*                                       user_data);

    private: // Others
        void resizeWindow();
        //void handleRenderQueue(const RenderPacket& render_packet);

    private:
        struct FrameData {
            // here used VkCommandBuffer, which is not RAII because its memory is going to be freed by command pool, which is already a RAII wrapper
            VkCommandBuffer command_buffer{};

            fe::vk::Fence     wait_fence{};
            fe::vk::Semaphore present_complete_semaphore{};

            VulkanShaderBuffer storage_buffer{};

            FrameData()  = default;
            ~FrameData() = default;
        };

        ResourceManager&                m_ResourceManager;
        IPlatformSystem&                m_PlatformSystem;
        std::reference_wrapper<IWindow> m_PrimaryWindow;

        VkPhysicalDevice m_PhysicalDevice{};
        fe::vk::Instance m_Instance{};
        fe::vk::Device   m_Device{};

        fe::vk::Allocator m_Allocator{};

        fe::vk::DescriptorSetLayout m_GlobalDescriptorSetLayout{};

        VulkanContext m_Context{};

        VulkanSwapchain                  m_Swapchain{ m_Context, m_PrimaryWindow };
        fe::vk::RenderPass               m_RenderPass{};
        std::vector<fe::vk::Framebuffer> m_Framebuffers{};
        VulkanImage                      m_DepthStencil{};

        fe::vk::CommandPool    m_CommandPool{};
        fe::vk::DescriptorPool m_DescriptorPool{};

        std::array<FrameData, MAX_CONCURRENT_FRAMES> m_FrameData{};
        std::vector<fe::vk::Semaphore>               m_RenderCompleteSemaphores{};

        uint32_t m_CurrentFrame{};
        uint32_t m_ImageIndex{};
    };
} // namespace fe
