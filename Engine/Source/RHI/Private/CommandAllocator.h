#pragma once

#include "Core/Types.h"
#include "RHI/CommandList.h"

#include <volk.h>
#include <memory>
#include <vector>

namespace Sapphire
{
    class CommandAllocator
    {
    public:
        [[nodiscard]] static std::unique_ptr<CommandAllocator> Create(VkDevice device, U32 queueFamily, ResourcePools& pools);
        ~CommandAllocator();

        [[nodiscard]] CommandList* Allocate();
        void Reset();

    private:
        CommandAllocator(VkDevice device, ResourcePools& pools);

        VkCommandPool m_CommandPool{};
        std::vector<std::unique_ptr<CommandList>> m_CommandLists;
        U32 m_UsedCount = 0;

        VkDevice m_Device{};
        ResourcePools& m_Pools;
    };
}
