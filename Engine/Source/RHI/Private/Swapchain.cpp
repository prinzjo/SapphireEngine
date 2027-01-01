#include "Swapchain.h"

#include "Util.h"

#include <algorithm>

namespace Sapphire
{
    constexpr VkFormat kPreferredFormats[] = {
        VK_FORMAT_B8G8R8A8_UNORM,
        VK_FORMAT_R8G8B8A8_UNORM,
    };

    std::unique_ptr<Swapchain> Swapchain::Create(const SwapchainDesc& desc)
    {
        auto swapchain = std::unique_ptr<Swapchain>(new Swapchain(desc));

        if (!swapchain->Recreate(desc.width, desc.height, desc.enableVSync))
            return nullptr;

        return swapchain;
    }

    Swapchain::Swapchain(const SwapchainDesc& desc)
        : m_PhysicalDevice(desc.physicalDevice), m_Device(desc.device), m_Surface(desc.surface)
    {
    }

    Swapchain::~Swapchain()
    {
        Destroy();
    }

    bool Swapchain::Recreate(const U32 width, const U32 height, const bool enableVSync)
    {
        if (width == 0 || height == 0)
            return true;

        vkDeviceWaitIdle(m_Device);
        Destroy();

        if (!ChooseOptimalProperties(width, height, enableVSync))
            return false;

        if (!CreateSwapchain())
            return false;

        return true;
    }

    VkResult Swapchain::Acquire(VkSemaphore signal, U32& imageIndex) const
    {
        return vkAcquireNextImageKHR(m_Device, m_Swapchain, U64_MAX, signal, VK_NULL_HANDLE, &imageIndex);
    }

    VkResult Swapchain::Present(VkQueue queue, VkSemaphore wait, const U32 imageIndex) const
    {
        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.pNext = nullptr;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = &wait;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = &m_Swapchain;
        presentInfo.pImageIndices = &imageIndex;
        presentInfo.pResults = nullptr;

        return vkQueuePresentKHR(queue, &presentInfo);
    }

    bool Swapchain::ChooseOptimalProperties(const U32 width, const U32 height, const bool enableVSync)
    {
        U32 surfaceFormatCount;
        VkCheck(vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, m_Surface, &surfaceFormatCount, nullptr));

        std::vector<VkSurfaceFormatKHR> surfaceFormats(surfaceFormatCount);
        VkCheck(vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, m_Surface, &surfaceFormatCount, surfaceFormats.data()));

        const auto surfaceFormat = ChooseSurfaceFormat(surfaceFormats);

        if (!surfaceFormat.has_value())
        {
            SAPPHIRE_ERROR("No suitable surface format found");
            return false;
        }

        m_SurfaceFormat = surfaceFormat.value();

        U32 presentModeCount;
        VkCheck(vkGetPhysicalDeviceSurfacePresentModesKHR(m_PhysicalDevice, m_Surface, &presentModeCount, nullptr));

        std::vector<VkPresentModeKHR> presentModes(presentModeCount);
        VkCheck(vkGetPhysicalDeviceSurfacePresentModesKHR(m_PhysicalDevice, m_Surface, &presentModeCount, presentModes.data()));

        // FIFO is required by Vulkan spec
        if (enableVSync)
            m_PresentMode = VK_PRESENT_MODE_FIFO_KHR;
        else
        {
            for (const auto& presentMode : presentModes)
            {
                if (presentMode == VK_PRESENT_MODE_MAILBOX_KHR)
                {
                    m_PresentMode = presentMode;
                    break;
                }

                if (presentMode == VK_PRESENT_MODE_IMMEDIATE_KHR)
                {
                    m_PresentMode = presentMode;
                    // don't break because mailbox is preferred
                }
            }
        }

        if (m_PresentMode == VK_PRESENT_MODE_MAX_ENUM_KHR)
        {
            m_PresentMode = VK_PRESENT_MODE_FIFO_KHR;
            SAPPHIRE_WARN("Requested present mode not found. Fallback to FIFO (VSync)");
        }

        VkSurfaceCapabilitiesKHR surfaceCapabilities;
        VkCheck(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_PhysicalDevice, m_Surface, &surfaceCapabilities));

        if (surfaceCapabilities.currentExtent.width == U32_MAX || surfaceCapabilities.currentExtent.height == U32_MAX)
        {
            m_Extent = { .width = std::clamp(width, surfaceCapabilities.minImageExtent.width, surfaceCapabilities.maxImageExtent.width),
                .height = std::clamp(height, surfaceCapabilities.minImageExtent.height, surfaceCapabilities.maxImageExtent.height) };
        }
        else
        {
            m_Extent = { .width = surfaceCapabilities.currentExtent.width, .height = surfaceCapabilities.currentExtent.height };
        }

        m_Transform = surfaceCapabilities.currentTransform;

        m_ImageCount = surfaceCapabilities.minImageCount + 1;
        if (surfaceCapabilities.maxImageCount > 0 && m_ImageCount > surfaceCapabilities.maxImageCount)
            m_ImageCount = surfaceCapabilities.maxImageCount;

        SAPPHIRE_INFO("Swapchain properties: Format {}, Present Mode {}, Image Count {}", static_cast<I32>(m_SurfaceFormat.format),
            static_cast<I32>(m_PresentMode), m_ImageCount);

        return true;
    }

    std::optional<VkSurfaceFormatKHR> Swapchain::ChooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& available)
    {
        for (const VkFormat preferred : kPreferredFormats)
            for (const VkSurfaceFormatKHR& candidate : available)
                if (candidate.format == preferred && candidate.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
                    return candidate;

        return std::nullopt;
    }

    bool Swapchain::CreateSwapchain()
    {
        VkSwapchainCreateInfoKHR swapchainInfo{};
        swapchainInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        swapchainInfo.pNext = nullptr;
        swapchainInfo.flags = 0;
        swapchainInfo.surface = m_Surface;
        swapchainInfo.minImageCount = m_ImageCount;
        swapchainInfo.imageFormat = m_SurfaceFormat.format;
        swapchainInfo.imageColorSpace = m_SurfaceFormat.colorSpace;
        swapchainInfo.imageExtent = { .width = m_Extent.width, .height = m_Extent.height };
        swapchainInfo.imageArrayLayers = 1;
        swapchainInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        swapchainInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        swapchainInfo.queueFamilyIndexCount = 0;
        swapchainInfo.pQueueFamilyIndices = nullptr;
        swapchainInfo.preTransform = m_Transform;
        swapchainInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapchainInfo.presentMode = m_PresentMode;
        swapchainInfo.clipped = VK_TRUE;
        swapchainInfo.oldSwapchain = VK_NULL_HANDLE;

        if (const VkResult result = vkCreateSwapchainKHR(m_Device, &swapchainInfo, nullptr, &m_Swapchain); result != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create Vulkan swapchain: {}", static_cast<I32>(result));
            return false;
        }

        VkCheck(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &m_ImageCount, nullptr));

        m_Images.resize(m_ImageCount);
        m_ImageViews.resize(m_ImageCount);
        m_PresentSemaphores.resize(m_ImageCount);

        VkCheck(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &m_ImageCount, m_Images.data()));

        VkImageViewCreateInfo imageViewInfo{};
        imageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        imageViewInfo.pNext = nullptr;
        imageViewInfo.flags = 0;
        imageViewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.format = m_SurfaceFormat.format;
        imageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        imageViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        imageViewInfo.subresourceRange.baseArrayLayer = 0;
        imageViewInfo.subresourceRange.baseMipLevel = 0;
        imageViewInfo.subresourceRange.layerCount = 1;
        imageViewInfo.subresourceRange.levelCount = 1;

        VkSemaphoreCreateInfo semaphoreCreateInfo{};
        semaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphoreCreateInfo.pNext = nullptr;
        semaphoreCreateInfo.flags = 0;

        for (U64 i = 0; i < m_ImageCount; i++)
        {
            imageViewInfo.image = m_Images[i];
            VkCheck(vkCreateImageView(m_Device, &imageViewInfo, nullptr, &m_ImageViews[i]));

            VkCheck(vkCreateSemaphore(m_Device, &semaphoreCreateInfo, nullptr, &m_PresentSemaphores[i]));
        }

        return true;
    }

    void Swapchain::Destroy()
    {
        for (const auto& semaphore : m_PresentSemaphores)
        {
            if (semaphore) vkDestroySemaphore(m_Device, semaphore, nullptr);
        }

        for (const auto& imageView : m_ImageViews)
        {
            if (imageView) vkDestroyImageView(m_Device, imageView, nullptr);
        }

        if (m_Swapchain)
            vkDestroySwapchainKHR(m_Device, m_Swapchain, nullptr);

        m_PresentSemaphores.clear();
        m_ImageViews.clear();
        m_Images.clear();
        m_Swapchain = VK_NULL_HANDLE;
    }

    VkImage Swapchain::GetImage(const U32 index) const
    {
        SAPPHIRE_ASSERT(index < m_ImageCount, "Swapchain image index out of bounds");
        return m_Images[index];
    }

    VkImageView Swapchain::GetImageView(const U32 index) const
    {
        SAPPHIRE_ASSERT(index < m_ImageCount, "Swapchain image index out of bounds");
        return m_ImageViews[index];
    }

    U32 Swapchain::GetImageCount() const
    {
        return m_ImageCount;
    }

    VkSemaphore Swapchain::GetPresentSemaphore(const U32 index) const
    {
        SAPPHIRE_ASSERT(index < m_ImageCount, "Swapchain semaphore index out of bounds");
        return m_PresentSemaphores[index];
    }

    VkExtent2D Swapchain::GetExtent() const
    {
        return m_Extent;
    }

    VkSurfaceFormatKHR Swapchain::GetFormat() const
    {
        return m_SurfaceFormat;
    }
}
