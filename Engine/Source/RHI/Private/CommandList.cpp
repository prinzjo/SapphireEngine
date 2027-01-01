#include "RHI/CommandList.h"

#include <volk.h>

#include "Util.h"

namespace Sapphire
{
    CommandList::CommandList(VkCommandBuffer commandBuffer, ResourcePools& pools)
        : m_CommandBuffer(commandBuffer), m_Pools(pools)
    {}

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
}
