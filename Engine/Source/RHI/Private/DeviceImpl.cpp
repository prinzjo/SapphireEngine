#include "DeviceImpl.h"

#include "Util.h"
#include "Core/Log.h"

#include <cstring>
#include <optional>
#include <vector>
#include <algorithm>
#include <chrono>

namespace Sapphire
{
    namespace
    {
        constexpr U32 kMinApiVersion = VK_API_VERSION_1_4;

        constexpr auto kValidationLayerName = "VK_LAYER_KHRONOS_validation";
        constexpr const char* kRequiredDeviceExtensions[] = {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        };

#define SAPPHIRE_REQUIRED_FEATURES(X) \
    X(core.features, samplerAnisotropy) \
    X(vk12, bufferDeviceAddress) \
    X(vk12, timelineSemaphore) \
    X(vk13, dynamicRendering) \
    X(vk13, synchronization2)

        struct FeatureChain
        {
            VkPhysicalDeviceFeatures2 core{};
            VkPhysicalDeviceVulkan12Features vk12{};
            VkPhysicalDeviceVulkan13Features vk13{};

            FeatureChain()
            {
                core.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
                Add(vk12, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES);
                Add(vk13, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES);
            }

            FeatureChain(const FeatureChain&) = delete;
            FeatureChain& operator=(const FeatureChain&) = delete;

        private:
            void Add(auto& features, VkStructureType type)
            {
                features.sType = type;
                features.pNext = core.pNext;
                core.pNext = &features;
            }
        };

        bool SupportsRequiredExtensions(VkPhysicalDevice gpu, const char* gpuName)
        {
            U32 count = 0;
            VkCheck(vkEnumerateDeviceExtensionProperties(gpu, nullptr, &count, nullptr));

            std::vector<VkExtensionProperties> supported(count);
            VkCheck(vkEnumerateDeviceExtensionProperties(gpu, nullptr, &count, supported.data()));

            bool allFound = true;

            for (const char* required : kRequiredDeviceExtensions)
            {
                const bool found = std::ranges::any_of(supported, [required](const VkExtensionProperties& extension)
                    { return strcmp(extension.extensionName, required) == 0; });

                if (!found)
                {
                    SAPPHIRE_INFO("Skipping GPU {}: extension {} not supported", gpuName, required);
                    allFound = false;
                }
            }

            return allFound;
        }

        // Family that can do graphics, compute and present (transfer is always included)
        std::optional<U32> FindGraphicsQueueFamily(VkPhysicalDevice gpu, VkSurfaceKHR surface)
        {
            U32 count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(gpu, &count, nullptr);

            std::vector<VkQueueFamilyProperties> families(count);
            vkGetPhysicalDeviceQueueFamilyProperties(gpu, &count, families.data());

            constexpr VkQueueFlags required = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;

            for (U32 i = 0; i < count; i++)
            {
                if ((families[i].queueFlags & required) != required)
                    continue;

                VkBool32 canPresent = VK_FALSE;
                VkCheck(vkGetPhysicalDeviceSurfaceSupportKHR(gpu, i, surface, &canPresent));

                if (canPresent)
                    return i;
            }

            return std::nullopt;
        }

        bool SupportsRequiredFeatures(VkPhysicalDevice gpu, const char* gpuName)
        {
            FeatureChain supported;
            vkGetPhysicalDeviceFeatures2(gpu, &supported.core);

            bool allFound = true;

#define X(group, feature) \
    if (!supported.group.feature) \
    { \
        SAPPHIRE_INFO("Skipping GPU {}: feature {} not supported", gpuName, #feature); \
        allFound = false; \
    }
            SAPPHIRE_REQUIRED_FEATURES(X)
#undef X

            return allFound;
        }
    }

    Device::Impl::~Impl()
    {
        if (device)
            vkDeviceWaitIdle(device);

        for (Frame& frame : frames)
        {
            if (frame.acquireSemaphore)
                vkDestroySemaphore(device, frame.acquireSemaphore, nullptr);
            frame.commandAllocator.reset();
        }

        if (timeline)
            vkDestroySemaphore(device, timeline, nullptr);

        swapchain.reset();

        if (device)
            vkDestroyDevice(device, nullptr);

        if (surface)
            vkDestroySurfaceKHR(instance, surface, nullptr);
        if (debugMessenger)
            vkDestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
        if (instance)
            vkDestroyInstance(instance, nullptr);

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
        appInfo.apiVersion = kMinApiVersion;

        std::vector<const char*> requestedInstanceLayers;
        if (desc.enableValidation)
            requestedInstanceLayers.push_back(kValidationLayerName);

        std::vector<const char*> requestedInstanceExtensions = desc.requiredPlatformExtensions;
        if (desc.enableValidation)
            requestedInstanceExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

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
                if (strcmp(layerName, kValidationLayerName) == 0)
                    desc.enableValidation = false;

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

    bool Device::Impl::CreateSurface()
    {
        surface = desc.pfnCreateSurface(instance);
        if (!surface)
            return false;

        return true;
    }

    bool Device::Impl::CreateDevice()
    {
        U32 count = 0;
        VkCheck(vkEnumeratePhysicalDevices(instance, &count, nullptr));

        std::vector<VkPhysicalDevice> gpus(count);
        VkCheck(vkEnumeratePhysicalDevices(instance, &count, gpus.data()));

        VkPhysicalDeviceProperties selected{};

        for (VkPhysicalDevice gpu : gpus)
        {
            VkPhysicalDeviceProperties properties;
            vkGetPhysicalDeviceProperties(gpu, &properties);

            if (properties.apiVersion < kMinApiVersion)
            {
                SAPPHIRE_INFO("Skipping GPU {}: Vulkan version too old", properties.deviceName);
                continue;
            }

            if (!SupportsRequiredExtensions(gpu, properties.deviceName))
                continue;

            const std::optional<U32> family = FindGraphicsQueueFamily(gpu, surface);
            if (!family)
            {
                SAPPHIRE_INFO("Skipping GPU {}: no queue for graphics, compute and present", properties.deviceName);
                continue;
            }

            if (!SupportsRequiredFeatures(gpu, properties.deviceName))
                continue;

            const bool isDiscrete = properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;

            // First suitable GPU is the fallback, a discrete one wins
            if (!physicalDevice || isDiscrete)
            {
                physicalDevice = gpu;
                graphicsQueue.family = family;
                selected = properties;
            }

            if (isDiscrete)
                break;
        }

        if (!physicalDevice)
        {
            SAPPHIRE_ERROR("No suitable GPU found ({} checked)", count);
            return false;
        }

        SAPPHIRE_INFO("Selected GPU {} (queue family {})", selected.deviceName, graphicsQueue.family.value());

        constexpr F32 queuePriority = 1.f;

        VkDeviceQueueCreateInfo graphicsQueueInfo{};
        graphicsQueueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        graphicsQueueInfo.pNext = nullptr;
        graphicsQueueInfo.flags = 0;
        graphicsQueueInfo.queueFamilyIndex = graphicsQueue.family.value();
        graphicsQueueInfo.queueCount = 1;
        graphicsQueueInfo.pQueuePriorities = &queuePriority;

        FeatureChain enabled;
#define X(group, feature) enabled.group.feature = VK_TRUE;
        SAPPHIRE_REQUIRED_FEATURES(X)
#undef X

        VkDeviceCreateInfo deviceCreateInfo{};
        deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        deviceCreateInfo.pNext = &enabled.core;
        deviceCreateInfo.flags = 0;
        deviceCreateInfo.queueCreateInfoCount = 1;
        deviceCreateInfo.pQueueCreateInfos = &graphicsQueueInfo;
        deviceCreateInfo.enabledLayerCount = 0;
        deviceCreateInfo.ppEnabledLayerNames = nullptr;
        deviceCreateInfo.enabledExtensionCount = std::size(kRequiredDeviceExtensions);
        deviceCreateInfo.ppEnabledExtensionNames = kRequiredDeviceExtensions;
        deviceCreateInfo.pEnabledFeatures = nullptr;

        if (VkResult res = vkCreateDevice(physicalDevice, &deviceCreateInfo, nullptr, &device); res != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create Vulkan device: {}", static_cast<I32>(res));
            return false;
        }

        volkLoadDevice(device);
        vkGetDeviceQueue(device, graphicsQueue.family.value(), 0, &graphicsQueue.handle);

        return true;
    }

    bool Device::Impl::CreateSwapchain()
    {
        SwapchainDesc swapchainDesc{};
        swapchainDesc.width = desc.framebufferWidth;
        swapchainDesc.height = desc.framebufferHeight;
        swapchainDesc.enableVSync = desc.enableVSync;
        swapchainDesc.physicalDevice = physicalDevice;
        swapchainDesc.device = device;
        swapchainDesc.surface = surface;
        swapchain = Swapchain::Create(swapchainDesc);

        if (!swapchain)
            return false;

        UpdateBackbuffers();
        return true;
    }

    bool Device::Impl::CreateFrames()
    {
        VkSemaphoreTypeCreateInfo semaphoreTypeCreateInfo{};
        semaphoreTypeCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO;
        semaphoreTypeCreateInfo.pNext = nullptr;
        semaphoreTypeCreateInfo.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
        semaphoreTypeCreateInfo.initialValue = 0;

        VkSemaphoreCreateInfo semaphoreCreateInfo{};
        semaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphoreCreateInfo.pNext = &semaphoreTypeCreateInfo;
        semaphoreCreateInfo.flags = 0;

        if (const VkResult res = vkCreateSemaphore(device, &semaphoreCreateInfo, nullptr, &timeline); res != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create timeline semaphore: {}", static_cast<I32>(res));
            return false;
        }

        semaphoreCreateInfo.pNext = nullptr;

        for (U32 i = 0; i < kFramesInFlight; i++)
        {
            frames[i].commandAllocator = CommandAllocator::Create(device, graphicsQueue.family.value(), pools);

            if (frames[i].commandAllocator == nullptr)
            {
                SAPPHIRE_ERROR("Failed to create command allocator");
                return false;
            }

            if (const VkResult res = vkCreateSemaphore(device, &semaphoreCreateInfo, nullptr, &frames[i].acquireSemaphore); res != VK_SUCCESS)
            {
                SAPPHIRE_ERROR("Failed to create semaphore: {}", static_cast<I32>(res));
                return false;
            }
        }

        return true;
    }

    bool Device::Impl::RecreateSwapchain(const U32 width, const U32 height)
    {
        if (width == 0 || height == 0)
            return true;

        if (!swapchain->Recreate(width, height, isResizing))
            return false;

        UpdateBackbuffers();
        return true;
    }

    void Device::Impl::UpdateBackbuffers()
    {
        for (const TextureHandle handle : backbuffers)
            pools.textures.Remove(handle);
        backbuffers.clear();

        for (U32 i = 0; i < swapchain->GetImageCount(); i++)
        {
            Texture texture{};
            texture.image = swapchain->GetImage(i);
            texture.view = swapchain->GetImageView(i);
            texture.extent = { .width = swapchain->GetExtent().width, .height = swapchain->GetExtent().height, .depth = 1 };
            texture.format = ConvertFormat(swapchain->GetFormat().format);

            backbuffers.push_back(pools.textures.Add(texture));
        }
    }

    VKAPI_ATTR VkBool32 VKAPI_CALL Device::Impl::DebugCallback(const VkDebugUtilsMessageSeverityFlagBitsEXT severity,
        VkDebugUtilsMessageTypeFlagsEXT, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void*)
    {
        // Suppress resize warning
        if (pCallbackData->pMessageIdName && strstr(pCallbackData->pMessageIdName, "SuboptimalSwapchain"))
            return VK_FALSE;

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
