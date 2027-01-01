#pragma once

typedef struct VkCommandBuffer_T* VkCommandBuffer;

namespace Sapphire
{
    struct ResourcePools;

    class CommandList
    {
    public:
        CommandList(const CommandList&) = delete;
        CommandList& operator=(const CommandList&) = delete;

    private:
        friend class CommandAllocator;
        friend class Device;

        CommandList(VkCommandBuffer commandBuffer, ResourcePools& pools);

        void Begin() const;
        void End() const;

        VkCommandBuffer m_CommandBuffer{};
        ResourcePools& m_Pools;
    };
}