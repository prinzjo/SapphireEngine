#pragma once

#include <optional>

#include "RHI/Device.h"
#include "Core/Types.h"

#include <volk.h>

#include "Swapchain.h"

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

        bool CreateInstance();
        bool CreateSurface();
        bool CreateDevice();
        bool CreateSwapchain();

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);

        ~Impl();
    };
}
