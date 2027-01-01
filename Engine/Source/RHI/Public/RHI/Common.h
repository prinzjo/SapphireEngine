#pragma once

#include <type_traits>

#include "Core/Types.h"

namespace Sapphire
{
    template<typename Enum>
    struct EnableBitMaskOperators
    {
        static constexpr bool enable = false;
    };

    template<typename Enum>
    constexpr std::enable_if_t<EnableBitMaskOperators<Enum>::enable, Enum>
    operator|(Enum lhs, Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;
        return static_cast<Enum>(
            static_cast<Underlying>(lhs) | static_cast<Underlying>(rhs));
    }

    template<typename Enum>
    constexpr std::enable_if_t<EnableBitMaskOperators<Enum>::enable, Enum>
    operator&(Enum lhs, Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;
        return static_cast<Enum>(
            static_cast<Underlying>(lhs) & static_cast<Underlying>(rhs));
    }

    template<typename Enum>
    constexpr std::enable_if_t<EnableBitMaskOperators<Enum>::enable, Enum>
    operator~(Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;
        return static_cast<Enum>(
            ~static_cast<Underlying>(rhs));
    }

    template<typename Enum>
    std::enable_if_t<EnableBitMaskOperators<Enum>::enable, Enum&>
    operator|=(Enum& lhs, Enum rhs)
    {
        lhs = lhs | rhs;
        return lhs;
    }

    template<typename Enum>
    std::enable_if_t<EnableBitMaskOperators<Enum>::enable, Enum&>
    operator&=(Enum& lhs, Enum rhs)
    {
        lhs = lhs & rhs;
        return lhs;
    }

    enum class Format
    {
        eUndefined,

        eR8Unorm,
        eR8Snorm,
        eR8Uint,
        eR8Sint,

        eRG8Unorm,
        eRG8Snorm,
        eRG8Uint,
        eRG8Sint,

        eRGBA8Unorm,
        eRGBA8Snorm,
        eRGBA8Uint,
        eRGBA8Sint,
        eRGBA8Srgb,

        eRGBA16Unorm,
        eRGBA16Snorm,
        eRGBA16Uint,
        eRGBA16Sint,
        eRGBA16Sfloat,

        eR32Uint,
        eR32Sint,
        eR32Sfloat,

        eRG32Uint,
        eRG32Sint,
        eRG32Sfloat,

        eRGB32Uint,
        eRGB32Sint,
        eRGB32Sfloat,

        eRGBA32Uint,
        eRGBA32Sint,
        eRGBA32Sfloat,

        eRGB10A2Unorm,
        eRGB10A2Uint,
        eRG11B10Ufloat,
        eRGB9E5Ufloat,

        eBGRA8Unorm,
        eBGRA8Srgb,

        eR16Unorm,
        eR16Snorm,
        eR16Sfloat,
        eR16Uint,
        eR16Sint,

        eRG16Unorm,
        eRG16Snorm,
        eRG16Sfloat,
        eRG16Uint,
        eRG16Sint,

        eRGB16Unorm,
        eRGB16Sfloat,

        eD32Sfloat,
    };

    enum class TextureType
    {
        eTextureUndefined,
        eTexture2D,
        eTexture3D,
        eTextureCube,
    };

    enum class TextureLayout
    {
        eUndefined,
        eGeneral,
        eColorAttachmentOptimal,
        eDepthAttachmentOptimal,
        eShaderReadOnlyOptimal,
        eTransferSrcOptimal,
        eTransferDstOptimal,
        ePresentSrc,
    };

    enum class PipelineStage
    {
        eUndefined = 0,
        eTopOfPipe = 1 << 0,
        eColorAttachmentOutput = 1 << 1,
        eTransfer = 1 << 2,
        eCopy = 1 << 3,
        eAllCommands = 1 << 4,
        eBottomOfPipe = 1 << 5,
        eCompute = 1 << 6,
        eFragment = 1 << 7,
        eEarlyFragmentTests = 1 << 8,
        eLateFragmentTests = 1 << 9,
        eAccelerationStructureBuild = 1 << 10,
        eIndirectDraw = 1 << 11,
    };

    template<>
    struct EnableBitMaskOperators<PipelineStage>
    {
        static constexpr bool enable = true;
    };

    enum class AccessMask
    {
        eNone = 0,
        eColorAttachmentWrite = 1 << 0,
        eColorAttachmentRead = 1 << 1,
        eDepthAttachmentRead = 1 << 2,
        eDepthAttachmentWrite = 1 << 3,
        eTransferWrite = 1 << 4,
        eTransferRead = 1 << 5,
        eShaderStorageWrite = 1 << 6,
        eShaderWrite = 1 << 7,
        eShaderRead = 1 << 8,
        eAccelerationStructureWrite = 1 << 9,
        eAccelerationStructureRead = 1 << 10,
        eIndirectCommandRead = 1 << 11,
    };

    template<>
    struct EnableBitMaskOperators<AccessMask>
    {
        static constexpr bool enable = true;
    };

    enum class MemoryUsage
    {
        eUndefined,
        eCpu,
        eGpu,
        eCpuToGpu,
    };

    enum class BufferUsage
    {
        eUndefined = 0,
        eVertexBuffer = 1 << 0,
        eIndexBuffer = 1 << 1,
        eUniformBuffer = 1 << 2,
        eStorageBuffer = 1 << 3,
        eTransferSrc = 1 << 4,
        eTransferDst = 1 << 5,
        eResourceDescriptorBuffer = 1 << 6,
        eSamplerDescriptorBuffer = 1 << 7,
        eShaderDeviceAddress = 1 << 8,
        eAccelerationStructureStorageBuffer = 1 << 9,
        eAccelerationStructureBuildInputReadOnly = 1 << 10,
        eIndirectBuffer = 1 << 11,
    };

    template<>
    struct EnableBitMaskOperators<BufferUsage>
    {
        static constexpr bool enable = true;
    };

    enum class ShaderStage
    {
        eUndefined = 0,
        eVertex = 1 << 0,
        eFragment = 1 << 1,
        eCompute = 1 << 2,
        eMesh = 1 << 3,
        eTask = 1 << 4,
    };

    template<>
    struct EnableBitMaskOperators<ShaderStage>
    {
        static constexpr bool enable = true;
    };

    enum class DescriptorType
    {
        eUndefined,
        eStorageBuffer,
        eUniformBuffer,
        eStorageTexture,
        eSampledImage,
        eSamplerState,
        eTextureSampler,
        eAccelerationStructure,
    };

    enum class IndexType
    {
        eUint32,
        eUint16,
    };

    enum class TextureUsage : U32
    {
        eNone = 0,
        eTransferSrc = 1 << 0,
        eTransferDst = 1 << 1,
        eSampled = 1 << 2,
        eColorAttachment = 1 << 3,
        eStorage = 1 << 4,
        eDepthAttachment = 1 << 5,
    };

    template<>
    struct EnableBitMaskOperators<TextureUsage>
    {
        static constexpr bool enable = true;
    };

    enum class TextureFilter
    {
        eNearest,
        eLinear,
    };

    enum class TextureWrapMode
    {
        eRepeat,
        eMirroredRepeat,
        eClampToEdge,
    };

    enum class BlendOp
    {
        eAlphaBlend,
        eAdditive,
    };

    struct Extent2D
    {
        U32 width;
        U32 height;
    };

    struct Offset2D
    {
        int32_t x;
        int32_t y;
    };

    struct Rect2D
    {
        Offset2D offset;
        Extent2D extent;
    };

    struct Extent3D
    {
        U32 width;
        U32 height;
        U32 depth;
    };

    struct ClearColor
    {
        float r;
        float g;
        float b;
        float a;
    };

    struct ClearDepth
    {
        float depth;
        U32 stencil;
    };

    enum class AccelerationStructureType
    {
        eBottomLevel,
        eTopLevel,
    };
}
