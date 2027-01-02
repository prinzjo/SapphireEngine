#pragma once

#include "Swapchain.h"
#include "ResourcePools.h"
#include "RHI/Device.h"
#include "Core/Types.h"

#include <volk.h>
#include <optional>
#include <chrono>

#include "CommandAllocator.h"

namespace Sapphire
{
    constexpr U32 kFramesInFlight = 2;
    constexpr auto kResizeSettleTime = std::chrono::milliseconds(200);

    struct Frame
    {
        std::unique_ptr<CommandAllocator> commandAllocator;
        CommandList* commandList{};
        VkSemaphore acquireSemaphore{};
        U64 timelineValue = 0;
    };

    struct Device::Impl
    {
        DeviceDesc desc;

        VkInstance instance{};
        VkDebugUtilsMessengerEXT debugMessenger{};
        VkSurfaceKHR surface{};

        VkPhysicalDevice physicalDevice{};
        VkDevice device{};

        struct Queue
        {
            std::optional<U32> family;
            VkQueue handle{};
        } graphicsQueue{};

        std::unique_ptr<Swapchain> swapchain;
        U32 framebufferWidth{}, framebufferHeight{};
        bool swapchainDirty = false;

        // VSync during resize causes lag on Wayland
        bool isResizing = false;
        std::chrono::steady_clock::time_point lastResize;

        ResourcePools pools;
        std::vector<TextureHandle> backbuffers;

        std::array<Frame, kFramesInFlight> frames;

        VkSemaphore timeline{};
        U64 frameNumber = 0;
        U32 imageIndex = 0;

        bool CreateInstance();
        bool CreateSurface();
        bool CreateDevice();
        bool CreateSwapchain();
        bool CreateFrames();

        bool RecreateSwapchain(U32 width, U32 height);
        void UpdateBackbuffers();

        Frame& GetCurrentFrame() { return frames[frameNumber % kFramesInFlight]; }

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);

        ~Impl();
    };
}
