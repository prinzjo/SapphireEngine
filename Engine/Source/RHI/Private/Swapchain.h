#pragma once

#include "Core/Types.h"

#include <volk.h>

#include <memory>
#include <optional>
#include <vector>

namespace Sapphire
{
    struct SwapchainDesc
    {
        VkPhysicalDevice physicalDevice{};
        VkDevice device{};
        VkSurfaceKHR surface{};
        U32 width{}, height{};
        bool enableVSync = true;
    };

    class Swapchain
    {
    public:
        [[nodiscard]] static std::unique_ptr<Swapchain> Create(const SwapchainDesc& desc);
        ~Swapchain();

        Swapchain(const Swapchain&) = delete;
        Swapchain& operator=(const Swapchain&) = delete;

        bool Recreate(U32 width, U32 height, bool isResizing = false);

        VkResult Acquire(VkSemaphore signal, U32& imageIndex) const;
        VkResult Present(VkQueue queue, VkSemaphore wait, U32 imageIndex) const;

        [[nodiscard]] VkImage GetImage(U32 index) const;
        [[nodiscard]] VkImageView GetImageView(U32 index) const;
        [[nodiscard]] U32 GetImageCount() const;
        [[nodiscard]] VkSemaphore GetPresentSemaphore(U32 index) const;
        [[nodiscard]] VkExtent2D GetExtent() const;
        [[nodiscard]] VkSurfaceFormatKHR GetFormat() const;

    private:
        Swapchain(const SwapchainDesc& desc);

        void UpdateExtent(U32 width, U32 height);
        [[nodiscard]] bool ChooseSurfaceProperties(bool enableVSync);
        static std::optional<VkSurfaceFormatKHR> ChooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& available);
        bool CreateSwapchain(VkPresentModeKHR presentMode);
        void Destroy();

        VkSwapchainKHR m_Swapchain{};
        VkExtent2D m_Extent{};
        VkSurfaceFormatKHR m_SurfaceFormat = { .format = VK_FORMAT_MAX_ENUM, .colorSpace = VK_COLOR_SPACE_MAX_ENUM_KHR };
        VkPresentModeKHR m_PresentMode = VK_PRESENT_MODE_MAX_ENUM_KHR;
        VkPresentModeKHR m_ResizePresentMode = VK_PRESENT_MODE_FIFO_KHR;
        VkSurfaceTransformFlagBitsKHR m_Transform{};

        std::vector<VkImage> m_Images{};
        std::vector<VkImageView> m_ImageViews{};
        std::vector<VkSemaphore> m_PresentSemaphores{};
        U32 m_ImageCount = 0;

        VkPhysicalDevice m_PhysicalDevice;
        VkDevice m_Device;
        VkSurfaceKHR m_Surface;
    };
}
