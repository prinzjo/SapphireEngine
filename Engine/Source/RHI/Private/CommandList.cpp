#include "RHI/CommandList.h"

#include <volk.h>

#include "ResourcePools.h"
#include "Util.h"

namespace Sapphire
{
    CommandList::CommandList(VkCommandBuffer commandBuffer, ResourcePools& pools)
        : m_CommandBuffer(commandBuffer), m_Pools(pools)
    {
    }

    void CommandList::Begin() const
    {
        VkCommandBufferBeginInfo commandBufferBeginInfo{};
        commandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        commandBufferBeginInfo.pNext = nullptr;
        commandBufferBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        commandBufferBeginInfo.pInheritanceInfo = nullptr;

        VkCheck(vkBeginCommandBuffer(m_CommandBuffer, &commandBufferBeginInfo));
    }

    void CommandList::End() const
    {
        VkCheck(vkEndCommandBuffer(m_CommandBuffer));
    }

    void CommandList::ResourceBarrier(const TextureBarrier& barrier) const
    {
        const auto texture = m_Pools.textures.Get(barrier.texture);
        SAPPHIRE_ASSERT(texture, "Invalid texture handle");

        VkImageMemoryBarrier2 imageMemoryBarrier{};
        imageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        imageMemoryBarrier.pNext = nullptr;
        imageMemoryBarrier.srcStageMask = BuildPipelineStage(barrier.srcStage);
        imageMemoryBarrier.srcAccessMask = ConvertAccessMask(barrier.srcAccess);
        imageMemoryBarrier.dstStageMask = BuildPipelineStage(barrier.dstStage);
        imageMemoryBarrier.dstAccessMask = ConvertAccessMask(barrier.dstAccess);
        imageMemoryBarrier.oldLayout = ConvertTextureLayout(barrier.oldLayout);
        imageMemoryBarrier.newLayout = ConvertTextureLayout(barrier.newLayout);
        imageMemoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        imageMemoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        imageMemoryBarrier.image = texture->image;
        imageMemoryBarrier.subresourceRange = GetFullSubresourceRange(texture->format);

        VkDependencyInfo dependencyInfo{};
        dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
        dependencyInfo.pNext = nullptr;
        dependencyInfo.dependencyFlags = 0;
        dependencyInfo.memoryBarrierCount = 0;
        dependencyInfo.pMemoryBarriers = nullptr;
        dependencyInfo.bufferMemoryBarrierCount = 0;
        dependencyInfo.pBufferMemoryBarriers = nullptr;
        dependencyInfo.imageMemoryBarrierCount = 1;
        dependencyInfo.pImageMemoryBarriers = &imageMemoryBarrier;

        vkCmdPipelineBarrier2(m_CommandBuffer, &dependencyInfo);
    }

    void CommandList::BeginPass(const PassInfo& pass) const
    {
        SAPPHIRE_ASSERT(pass.clearColors.empty() || pass.clearColors.size() == pass.renderTargets.size(),
            "Clear color count must match render target count");

        std::vector<VkRenderingAttachmentInfo> colorAttachments(pass.renderTargets.size());

        for (size_t i = 0; i < pass.renderTargets.size(); i++)
        {
            const auto texture = m_Pools.textures.Get(pass.renderTargets[i]);
            SAPPHIRE_ASSERT(texture, "Invalid texture handle");

            const bool clear = !pass.clearColors.empty();

            VkRenderingAttachmentInfo attachment{};
            attachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
            attachment.pNext = nullptr;
            attachment.imageView = texture->view;
            attachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            attachment.loadOp = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
            attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            if (clear)
                attachment.clearValue.color = { pass.clearColors[i].r, pass.clearColors[i].g,
                    pass.clearColors[i].b, pass.clearColors[i].a };

            colorAttachments[i] = attachment;
        }

        VkRenderingAttachmentInfo depthAttachment{};
        if (pass.depthStencil)
        {
            const auto texture = m_Pools.textures.Get(pass.depthStencil);
            SAPPHIRE_ASSERT(texture, "Invalid texture handle");

            const bool clear = pass.clearDepth.depth != -1.f;

            depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
            depthAttachment.pNext = nullptr;
            depthAttachment.imageView = texture->view;
            depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
            depthAttachment.loadOp = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
            depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            if (clear)
                depthAttachment.clearValue.depthStencil = { .depth = pass.clearDepth.depth, .stencil = pass.clearDepth.stencil };
        }

        Texture* target0;
        if (!pass.renderTargets.empty())
            target0 = m_Pools.textures.Get(pass.renderTargets[0]);
        else
            target0 = m_Pools.textures.Get(pass.depthStencil);

        VkRenderingInfo renderingInfo{};
        renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.renderArea.offset = { .x = 0, .y = 0 };
        renderingInfo.renderArea.extent = { .width = target0->extent.width, .height = target0->extent.height };
        renderingInfo.layerCount = 1;
        renderingInfo.colorAttachmentCount = static_cast<U32>(colorAttachments.size());
        renderingInfo.pColorAttachments = colorAttachments.data();
        if (pass.depthStencil)
            renderingInfo.pDepthAttachment = &depthAttachment;
        renderingInfo.viewMask = 0;

        vkCmdBeginRendering(m_CommandBuffer, &renderingInfo);
    }

    void CommandList::EndPass() const
    {
        vkCmdEndRendering(m_CommandBuffer);
    }

    void CommandList::SetViewport(const Rect2D& viewport) const
    {
        VkViewport vkViewport{};
        vkViewport.x = static_cast<F32>(viewport.offset.x);
        vkViewport.y = static_cast<F32>(viewport.offset.y);
        vkViewport.width = static_cast<F32>(viewport.extent.width);
        vkViewport.height = static_cast<F32>(viewport.extent.height);
        vkViewport.minDepth = 0.f;
        vkViewport.maxDepth = 1.f;

        vkCmdSetViewport(m_CommandBuffer, 0, 1, &vkViewport);
    }

    void CommandList::SetScissor(const Rect2D& scissor) const
    {
        VkRect2D vkScissor{};
        vkScissor.offset = { .x = scissor.offset.x, .y = scissor.offset.y };
        vkScissor.extent = { .width = scissor.extent.width, .height = scissor.extent.height };

        vkCmdSetScissor(m_CommandBuffer, 0, 1, &vkScissor);
    }
}
