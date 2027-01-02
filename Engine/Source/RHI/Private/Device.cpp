#include "RHI/Device.h"

#include "Core/Log.h"
#include "DeviceImpl.h"
#include "Util.h"

#include <volk.h>

#include <utility>

namespace Sapphire
{
    std::unique_ptr<Device> Device::Create(DeviceDesc desc)
    {
        SAPPHIRE_ASSERT(desc.pfnCreateSurface != nullptr, "DeviceDesc::pfnCreateSurface is null");

        auto impl = std::make_unique<Impl>();
        impl->desc = std::move(desc);
        impl->framebufferWidth = impl->desc.framebufferWidth;
        impl->framebufferHeight = impl->desc.framebufferHeight;

        if (volkInitialize() != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to initialize volk Vulkan loader");
            return nullptr;
        }

        if (!impl->CreateInstance())
            return nullptr;

        if (!impl->CreateSurface())
            return nullptr;

        if (!impl->CreateDevice())
            return nullptr;

        if (!impl->CreateSwapchain())
            return nullptr;

        if (!impl->CreateFrames())
            return nullptr;

        return std::unique_ptr<Device>(new Device(std::move(impl)));
    }

    Device::Device(std::unique_ptr<Impl> impl)
        : m_Impl(std::move(impl))
    {
    }

    Device::~Device() = default;

    CommandList* Device::BeginFrame() const
    {
        if (m_Impl->isResizing && std::chrono::steady_clock::now() - m_Impl->lastResize > kResizeSettleTime)
        {
            m_Impl->isResizing = false;
            m_Impl->swapchainDirty = true;
        }

        if (m_Impl->framebufferWidth == 0 || m_Impl->framebufferHeight == 0)
            return nullptr;

        if (m_Impl->swapchainDirty)
        {
            if (!m_Impl->RecreateSwapchain(m_Impl->framebufferWidth, m_Impl->framebufferHeight))
                return nullptr;
            m_Impl->swapchainDirty = false;
        }

        Frame& frame = m_Impl->GetCurrentFrame();

        VkSemaphoreWaitInfo waitInfo{};
        waitInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO;
        waitInfo.pNext = nullptr;
        waitInfo.flags = 0;
        waitInfo.semaphoreCount = 1;
        waitInfo.pSemaphores = &m_Impl->timeline;
        waitInfo.pValues = &frame.timelineValue;

        VkCheck(vkWaitSemaphores(m_Impl->device, &waitInfo, U64_MAX));

        const VkResult result = m_Impl->swapchain->Acquire(frame.acquireSemaphore, m_Impl->imageIndex);

        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
            m_Impl->swapchainDirty = true;

        if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
            return nullptr;

        frame.commandAllocator->Reset();
        frame.commandList = frame.commandAllocator->Allocate();
        frame.commandList->Begin();

        return frame.commandList;
    }

    void Device::EndFrame() const
    {
        Frame& frame = m_Impl->GetCurrentFrame();
        VkSemaphore presentSemaphore = m_Impl->swapchain->GetPresentSemaphore(m_Impl->imageIndex);

        frame.commandList->End();
        frame.timelineValue = m_Impl->frameNumber + 1;

        VkSemaphoreSubmitInfo waitInfo{};
        waitInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        waitInfo.semaphore = frame.acquireSemaphore;
        waitInfo.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;

        VkSemaphoreSubmitInfo signalInfos[2]{};
        signalInfos[0].sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        signalInfos[0].semaphore = presentSemaphore;
        signalInfos[0].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;

        signalInfos[1].sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        signalInfos[1].semaphore = m_Impl->timeline;
        signalInfos[1].value = frame.timelineValue;
        signalInfos[1].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;

        VkCommandBufferSubmitInfo commandBufferInfo{};
        commandBufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
        commandBufferInfo.commandBuffer = frame.commandList->m_CommandBuffer;

        VkSubmitInfo2 submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
        submitInfo.waitSemaphoreInfoCount = 1;
        submitInfo.pWaitSemaphoreInfos = &waitInfo;
        submitInfo.commandBufferInfoCount = 1;
        submitInfo.pCommandBufferInfos = &commandBufferInfo;
        submitInfo.signalSemaphoreInfoCount = static_cast<U32>(std::size(signalInfos));
        submitInfo.pSignalSemaphoreInfos = signalInfos;

        VkCheck(vkQueueSubmit2(m_Impl->graphicsQueue.handle, 1, &submitInfo, VK_NULL_HANDLE));

        const VkResult result = m_Impl->swapchain->Present(m_Impl->graphicsQueue.handle, presentSemaphore, m_Impl->imageIndex);

        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
            m_Impl->swapchainDirty = true;
        else if (result != VK_SUCCESS)
            SAPPHIRE_ERROR("Failed to present: {}", static_cast<I32>(result));

        m_Impl->frameNumber++;
    }

    void Device::Resize(const U32 width, const U32 height) const
    {
        m_Impl->framebufferWidth = width;
        m_Impl->framebufferHeight = height;

        m_Impl->swapchainDirty = true;
        m_Impl->isResizing = true;
        m_Impl->lastResize = std::chrono::steady_clock::now();
    }

    TextureHandle Device::GetBackbuffer() const
    {
        return m_Impl->backbuffers[m_Impl->imageIndex];
    }
}
