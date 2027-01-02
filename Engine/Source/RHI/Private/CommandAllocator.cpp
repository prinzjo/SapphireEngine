#include "CommandAllocator.h"

#include "Util.h"

namespace Sapphire
{
    std::unique_ptr<CommandAllocator> CommandAllocator::Create(VkDevice device, const U32 queueFamily, ResourcePools& pools)
    {
        auto allocator = std::unique_ptr<CommandAllocator>(new CommandAllocator(device, pools));

        VkCommandPoolCreateInfo commandPoolCreateInfo{};
        commandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        commandPoolCreateInfo.pNext = nullptr;
        commandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
        commandPoolCreateInfo.queueFamilyIndex = queueFamily;

        if (const VkResult result = vkCreateCommandPool(device, &commandPoolCreateInfo, nullptr, &allocator->m_CommandPool);
            result != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create command pool: {}", static_cast<I32>(result));
            return nullptr;
        }

        return allocator;
    }

    CommandAllocator::CommandAllocator(VkDevice device, ResourcePools& pools)
        : m_Device(device), m_Pools(pools)
    {
    }

    CommandAllocator::~CommandAllocator()
    {
        if (m_CommandPool)
            vkDestroyCommandPool(m_Device, m_CommandPool, nullptr);
    }

    CommandList* CommandAllocator::Allocate()
    {
        if (m_UsedCount < m_CommandLists.size())
            return m_CommandLists[m_UsedCount++].get();

        VkCommandBufferAllocateInfo commandBufferAllocInfo{};
        commandBufferAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        commandBufferAllocInfo.pNext = nullptr;
        commandBufferAllocInfo.commandBufferCount = 1;
        commandBufferAllocInfo.commandPool = m_CommandPool;
        commandBufferAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

        VkCommandBuffer commandBuffer{};
        VkCheck(vkAllocateCommandBuffers(m_Device, &commandBufferAllocInfo, &commandBuffer));

        m_CommandLists.push_back(std::unique_ptr<CommandList>(new CommandList(commandBuffer, m_Pools)));
        m_UsedCount++;

        return m_CommandLists.back().get();
    }

    void CommandAllocator::Reset()
    {
        VkCheck(vkResetCommandPool(m_Device, m_CommandPool, 0));
        m_UsedCount = 0;
    }
}
