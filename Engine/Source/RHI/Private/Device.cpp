#include "RHI/Device.h"

#include "Core/Log.h"
#include "Util.h"

#include <cstring>
#include <utility>
#include <vector>
#include <volk.h>

#include "Core/Types.h"

namespace Sapphire
{
    constexpr auto kValidationLayerName = "VK_LAYER_KHRONOS_validation";

    struct Device::Impl
    {
        DeviceDesc desc;

        VkInstance instance{};
        VkDebugUtilsMessengerEXT debugMessenger{};

        bool CreateInstance();

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
            VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);

        ~Impl();
    };

    std::unique_ptr<Device> Device::Create(DeviceDesc desc)
    {
        auto impl = std::make_unique<Impl>();
        impl->desc = std::move(desc);

        if (volkInitialize() != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to initialized volk Vulkan loader");
            return nullptr;
        }

        if (!impl->CreateInstance())
            return nullptr;

        return std::unique_ptr<Device>(new Device(std::move(impl)));
    }

    Device::Device(std::unique_ptr<Impl> impl)
        : m_Impl(std::move(impl))
    {
    }

    Device::~Device() = default;

    Device::Impl::~Impl()
    {
        if (debugMessenger) vkDestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
        if (instance) vkDestroyInstance(instance, nullptr);

        volkFinalize();
    }

    bool Device::Impl::CreateInstance()
    {
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pNext = nullptr;
        appInfo.pApplicationName = desc.applicationName.c_str();
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "SapphireEngine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_MAKE_API_VERSION(0, 1, 4, 0);

        std::vector<const char*> requestedInstanceLayers;
        if (desc.enableValidation) requestedInstanceLayers.push_back(kValidationLayerName);

        std::vector<const char*> requestedInstanceExtensions = desc.requiredPlatformExtensions;
        if (desc.enableValidation) requestedInstanceExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

        VkDebugUtilsMessengerCreateInfoEXT debugMessengerInfo{};
        debugMessengerInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        debugMessengerInfo.pNext = nullptr;
        debugMessengerInfo.flags = 0;
        debugMessengerInfo.messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT;
        debugMessengerInfo.messageType =
            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT;
        debugMessengerInfo.pUserData = nullptr;
        debugMessengerInfo.pfnUserCallback = DebugCallback;

        constexpr VkValidationFeatureEnableEXT enables[] = { VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT,
            VK_VALIDATION_FEATURE_ENABLE_BEST_PRACTICES_EXT };
        VkValidationFeaturesEXT validationFeatures{};
        validationFeatures.sType = VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT;
        validationFeatures.enabledValidationFeatureCount = std::size(enables);
        validationFeatures.pEnabledValidationFeatures = enables;
        validationFeatures.pNext = &debugMessengerInfo;

        U32 layerCount;
        VkCheck(vkEnumerateInstanceLayerProperties(&layerCount, nullptr));

        std::vector<VkLayerProperties> supportedLayers(layerCount);
        VkCheck(vkEnumerateInstanceLayerProperties(&layerCount, supportedLayers.data()));

        std::vector<const char*> instanceLayers;
        std::vector<const char*> instanceExtensions;

        for (const char* layerName : requestedInstanceLayers)
        {
            bool found = false;

            for (const VkLayerProperties& layer : supportedLayers)
            {
                if (strcmp(layerName, layer.layerName) == 0)
                {
                    found = true;
                    instanceLayers.push_back(layerName);
                    break;
                }
            }

            if (!found)
            {
                if (strcmp(layerName, kValidationLayerName) == 0) desc.enableValidation = false;

                SAPPHIRE_WARN("Layer {} not supported", layerName);
            }
        }

        U32 extensionCount;
        VkCheck(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr));

        std::vector<VkExtensionProperties> supportedExtensions(extensionCount);
        VkCheck(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, supportedExtensions.data()));

        for (const char* extensionName : requestedInstanceExtensions)
        {
            bool found = false;

            for (const VkExtensionProperties& extension : supportedExtensions)
            {
                if (strcmp(extensionName, extension.extensionName) == 0)
                {
                    found = true;
                    instanceExtensions.push_back(extensionName);
                    break;
                }
            }

            if (!found)
            {
                for (const auto requiredExtension : desc.requiredPlatformExtensions)
                {
                    if (strcmp(requiredExtension, extensionName) == 0)
                    {
                        SAPPHIRE_ERROR("Required platform extension {} not supported", requiredExtension);
                        return false;
                    }
                }

                SAPPHIRE_WARN("Extension {} not supported", extensionName);
            }
        }

        VkInstanceCreateInfo instanceInfo{};
        instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;

        instanceInfo.pNext = desc.enableValidation ? &validationFeatures : nullptr;

        instanceInfo.flags = 0;
        instanceInfo.pApplicationInfo = &appInfo;
        instanceInfo.enabledLayerCount = static_cast<U32>(instanceLayers.size());
        instanceInfo.ppEnabledLayerNames = instanceLayers.data();
        instanceInfo.enabledExtensionCount = static_cast<U32>(instanceExtensions.size());
        instanceInfo.ppEnabledExtensionNames = instanceExtensions.data();

        if (VkResult res = vkCreateInstance(&instanceInfo, nullptr, &instance); res != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create Vulkan instance: {}", static_cast<I32>(res));
            return false;
        }

        volkLoadInstance(instance);

        if (desc.enableValidation)
        {
            if (vkCreateDebugUtilsMessengerEXT(instance, &debugMessengerInfo, nullptr, &debugMessenger) != VK_SUCCESS)
            {
                SAPPHIRE_WARN("Failed to create Vulkan debug messenger");
                desc.enableValidation = false;
            }
        }

        return true;
    }

    VKAPI_ATTR VkBool32 VKAPI_CALL Device::Impl::DebugCallback(const VkDebugUtilsMessageSeverityFlagBitsEXT severity,
        VkDebugUtilsMessageTypeFlagsEXT, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void*)
    {
        switch (severity)
        {
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
                SAPPHIRE_ERROR("{}", pCallbackData->pMessage);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
                SAPPHIRE_WARN("{}", pCallbackData->pMessage);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
                SAPPHIRE_INFO("{}", pCallbackData->pMessage);
                break;
            default:
                break;
        }

        return VK_FALSE;
    }
}
