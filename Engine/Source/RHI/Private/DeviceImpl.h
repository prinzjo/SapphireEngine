#pragma once


#include "Swapchain.h"
#include "ResourcePools.h"
#include "RHI/Device.h"
#include "Core/Types.h"

#include <volk.h>
#include <optional>


namespace Sapphire
{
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

        ResourcePools pools;
        std::vector<TextureHandle> backbuffers;

        bool CreateInstance();
        bool CreateSurface();
        bool CreateDevice();
        bool CreateSwapchain();
        bool RecreateSwapchain(U32 width, U32 height);

        void UpdateBackbuffers();

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);

        ~Impl();
    };
}
