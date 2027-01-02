#pragma once

#include <vector>

#include "Common.h"
#include "Texture.h"

typedef struct VkCommandBuffer_T* VkCommandBuffer;

namespace Sapphire
{
    struct ResourcePools;

    struct TextureBarrier
    {
        TextureHandle texture;
        TextureLayout oldLayout = TextureLayout::eUndefined;
        TextureLayout newLayout = TextureLayout::eUndefined;
        PipelineStage srcStage = PipelineStage::eUndefined;
        PipelineStage dstStage = PipelineStage::eUndefined;
        AccessMask srcAccess = AccessMask::eNone;
        AccessMask dstAccess = AccessMask::eNone;
    };

    struct PassInfo
    {
        std::vector<TextureHandle> renderTargets;
        std::vector<ClearColor> clearColors;

        TextureHandle depthStencil;
        ClearDepth clearDepth = { .depth = -1.0f, .stencil = 0 };
    };

    class CommandList
    {
    public:
        CommandList(const CommandList&) = delete;
        CommandList& operator=(const CommandList&) = delete;

        void ResourceBarrier(const TextureBarrier& barrier) const;

        void BeginPass(const PassInfo& pass) const;
        void EndPass() const;

        void SetViewport(const Rect2D& viewport) const;
        void SetScissor(const Rect2D& scissor) const;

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