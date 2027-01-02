#pragma once

#include <Core/Log.h>
#include <Core/Assert.h>
#include <RHI/Common.h>

#include <volk.h>

namespace Sapphire
{
#define VkCheck(call) \
    do \
    { \
        const VkResult result = (call); \
        if (result != VK_SUCCESS) \
        { \
            SAPPHIRE_ERROR("{} returned {}", #call, static_cast<int>(result)); \
            SAPPHIRE_DEBUG_BREAK; \
        } \
    } while (false)

    inline VkFormat ConvertFormat(const Format format)
    {
        switch (format)
        {
            case Format::eUndefined: return VK_FORMAT_UNDEFINED;
            case Format::eD32Sfloat: return VK_FORMAT_D32_SFLOAT;

            case Format::eR8Unorm: return VK_FORMAT_R8_UNORM;
            case Format::eR8Snorm: return VK_FORMAT_R8_SNORM;
            case Format::eR8Uint:  return VK_FORMAT_R8_UINT;
            case Format::eR8Sint:  return VK_FORMAT_R8_SINT;

            case Format::eRG8Unorm: return VK_FORMAT_R8G8_UNORM;
            case Format::eRG8Snorm: return VK_FORMAT_R8G8_SNORM;
            case Format::eRG8Uint:  return VK_FORMAT_R8G8_UINT;
            case Format::eRG8Sint:  return VK_FORMAT_R8G8_SINT;

            case Format::eRGBA8Unorm: return VK_FORMAT_R8G8B8A8_UNORM;
            case Format::eRGBA8Snorm: return VK_FORMAT_R8G8B8A8_SNORM;
            case Format::eRGBA8Uint:  return VK_FORMAT_R8G8B8A8_UINT;
            case Format::eRGBA8Sint:  return VK_FORMAT_R8G8B8A8_SINT;
            case Format::eRGBA8Srgb:  return VK_FORMAT_R8G8B8A8_SRGB;
            case Format::eBGRA8Unorm: return VK_FORMAT_B8G8R8A8_UNORM;
            case Format::eBGRA8Srgb:  return VK_FORMAT_B8G8R8A8_SRGB;

            case Format::eR16Unorm:  return VK_FORMAT_R16_UNORM;
            case Format::eR16Sint:   return VK_FORMAT_R16_SINT;
            case Format::eR16Snorm:  return VK_FORMAT_R16_SNORM;
            case Format::eR16Uint:   return VK_FORMAT_R16_UINT;
            case Format::eR16Sfloat: return VK_FORMAT_R16_SFLOAT;

            case Format::eRG16Unorm:  return VK_FORMAT_R16G16_UNORM;
            case Format::eRG16Sfloat: return VK_FORMAT_R16G16_SFLOAT;
            case Format::eRG16Sint:   return VK_FORMAT_R16G16_SINT;
            case Format::eRG16Snorm:  return VK_FORMAT_R16G16_SNORM;
            case Format::eRG16Uint:   return VK_FORMAT_R16G16_UINT;

            case Format::eRGB16Unorm:  return VK_FORMAT_R16G16B16_UNORM;
            case Format::eRGB16Sfloat: return VK_FORMAT_R16G16B16_SFLOAT;

            case Format::eRGBA16Unorm:  return VK_FORMAT_R16G16B16A16_UNORM;
            case Format::eRGBA16Snorm:  return VK_FORMAT_R16G16B16A16_SNORM;
            case Format::eRGBA16Uint:   return VK_FORMAT_R16G16B16A16_UINT;
            case Format::eRGBA16Sint:   return VK_FORMAT_R16G16B16A16_SINT;
            case Format::eRGBA16Sfloat: return VK_FORMAT_R16G16B16A16_SFLOAT;

            case Format::eR32Uint:   return VK_FORMAT_R32_UINT;
            case Format::eR32Sint:   return VK_FORMAT_R32_SINT;
            case Format::eR32Sfloat: return VK_FORMAT_R32_SFLOAT;

            case Format::eRG32Uint:   return VK_FORMAT_R32G32_UINT;
            case Format::eRG32Sint:   return VK_FORMAT_R32G32_SINT;
            case Format::eRG32Sfloat: return VK_FORMAT_R32G32_SFLOAT;

            case Format::eRGB32Uint:   return VK_FORMAT_R32G32B32_UINT;
            case Format::eRGB32Sint:   return VK_FORMAT_R32G32B32_SINT;
            case Format::eRGB32Sfloat: return VK_FORMAT_R32G32B32_SFLOAT;

            case Format::eRGBA32Uint:   return VK_FORMAT_R32G32B32A32_UINT;
            case Format::eRGBA32Sint:   return VK_FORMAT_R32G32B32A32_SINT;
            case Format::eRGBA32Sfloat: return VK_FORMAT_R32G32B32A32_SFLOAT;

            case Format::eRGB10A2Unorm:  return VK_FORMAT_A2B10G10R10_UNORM_PACK32;
            case Format::eRGB10A2Uint:   return VK_FORMAT_A2B10G10R10_UINT_PACK32;
            case Format::eRG11B10Ufloat: return VK_FORMAT_B10G11R11_UFLOAT_PACK32;
            case Format::eRGB9E5Ufloat:  return VK_FORMAT_E5B9G9R9_UFLOAT_PACK32;

            default: return VK_FORMAT_UNDEFINED;
        }
    }

    inline Format ConvertFormat(const VkFormat format)
    {
        switch (format)
        {
            case VK_FORMAT_UNDEFINED:  return Format::eUndefined;
            case VK_FORMAT_D32_SFLOAT: return Format::eD32Sfloat;

            case VK_FORMAT_R8_UNORM: return Format::eR8Unorm;
            case VK_FORMAT_R8_SNORM: return Format::eR8Snorm;
            case VK_FORMAT_R8_UINT:  return Format::eR8Uint;
            case VK_FORMAT_R8_SINT:  return Format::eR8Sint;

            case VK_FORMAT_R8G8_UNORM: return Format::eRG8Unorm;
            case VK_FORMAT_R8G8_SNORM: return Format::eRG8Snorm;
            case VK_FORMAT_R8G8_UINT:  return Format::eRG8Uint;
            case VK_FORMAT_R8G8_SINT:  return Format::eRG8Sint;

            case VK_FORMAT_R8G8B8A8_UNORM: return Format::eRGBA8Unorm;
            case VK_FORMAT_R8G8B8A8_SNORM: return Format::eRGBA8Snorm;
            case VK_FORMAT_R8G8B8A8_UINT:  return Format::eRGBA8Uint;
            case VK_FORMAT_R8G8B8A8_SINT:  return Format::eRGBA8Sint;
            case VK_FORMAT_R8G8B8A8_SRGB:  return Format::eRGBA8Srgb;
            case VK_FORMAT_B8G8R8A8_UNORM: return Format::eBGRA8Unorm;
            case VK_FORMAT_B8G8R8A8_SRGB:  return Format::eBGRA8Srgb;

            case VK_FORMAT_R16_UNORM:  return Format::eR16Unorm;
            case VK_FORMAT_R16_SNORM:  return Format::eR16Snorm;
            case VK_FORMAT_R16_SFLOAT: return Format::eR16Sfloat;
            case VK_FORMAT_R16_UINT:   return Format::eR16Uint;
            case VK_FORMAT_R16_SINT:   return Format::eR16Sint;

            case VK_FORMAT_R16G16_UNORM:  return Format::eRG16Unorm;
            case VK_FORMAT_R16G16_SFLOAT: return Format::eRG16Sfloat;
            case VK_FORMAT_R16G16_UINT:   return Format::eRG16Uint;
            case VK_FORMAT_R16G16_SINT:   return Format::eRG16Sint;
            case VK_FORMAT_R16G16_SNORM:  return Format::eRG16Snorm;

            case VK_FORMAT_R16G16B16_UNORM:  return Format::eRGB16Unorm;
            case VK_FORMAT_R16G16B16_SFLOAT: return Format::eRGB16Sfloat;

            case VK_FORMAT_R16G16B16A16_UNORM:  return Format::eRGBA16Unorm;
            case VK_FORMAT_R16G16B16A16_SNORM:  return Format::eRGBA16Snorm;
            case VK_FORMAT_R16G16B16A16_UINT:   return Format::eRGBA16Uint;
            case VK_FORMAT_R16G16B16A16_SINT:   return Format::eRGBA16Sint;
            case VK_FORMAT_R16G16B16A16_SFLOAT: return Format::eRGBA16Sfloat;

            case VK_FORMAT_R32_UINT:   return Format::eR32Uint;
            case VK_FORMAT_R32_SINT:   return Format::eR32Sint;
            case VK_FORMAT_R32_SFLOAT: return Format::eR32Sfloat;

            case VK_FORMAT_R32G32_UINT:   return Format::eRG32Uint;
            case VK_FORMAT_R32G32_SINT:   return Format::eRG32Sint;
            case VK_FORMAT_R32G32_SFLOAT: return Format::eRG32Sfloat;

            case VK_FORMAT_R32G32B32_UINT:   return Format::eRGB32Uint;
            case VK_FORMAT_R32G32B32_SINT:   return Format::eRGB32Sint;
            case VK_FORMAT_R32G32B32_SFLOAT: return Format::eRGB32Sfloat;

            case VK_FORMAT_R32G32B32A32_UINT:   return Format::eRGBA32Uint;
            case VK_FORMAT_R32G32B32A32_SINT:   return Format::eRGBA32Sint;
            case VK_FORMAT_R32G32B32A32_SFLOAT: return Format::eRGBA32Sfloat;

            case VK_FORMAT_A2B10G10R10_UNORM_PACK32: return Format::eRGB10A2Unorm;
            case VK_FORMAT_A2B10G10R10_UINT_PACK32:  return Format::eRGB10A2Uint;
            case VK_FORMAT_B10G11R11_UFLOAT_PACK32:  return Format::eRG11B10Ufloat;
            case VK_FORMAT_E5B9G9R9_UFLOAT_PACK32:   return Format::eRGB9E5Ufloat;

            default: return Format::eUndefined;
        }
    }

    inline VkImageViewType ConvertTextureViewType(const TextureType type)
    {
        switch (type)
        {
            case TextureType::eTexture2D:
                return VK_IMAGE_VIEW_TYPE_2D;
            case TextureType::eTexture3D:
                return VK_IMAGE_VIEW_TYPE_3D;
            case TextureType::eTextureCube:
                return VK_IMAGE_VIEW_TYPE_CUBE;
            case TextureType::eTextureUndefined:
            default:
                return VK_IMAGE_VIEW_TYPE_MAX_ENUM;
        }
    }

    inline VkImageType ConvertTextureType(const TextureType type)
    {
        switch (type)
        {
            case TextureType::eTexture2D:
            case TextureType::eTextureCube:
                return VK_IMAGE_TYPE_2D;
            case TextureType::eTexture3D:
                return VK_IMAGE_TYPE_3D;
            case TextureType::eTextureUndefined:
            default:
                return VK_IMAGE_TYPE_MAX_ENUM;
        }
    }

    inline VkImageLayout ConvertTextureLayout(const TextureLayout layout)
    {
        switch (layout)
        {
            case TextureLayout::eGeneral:
                return VK_IMAGE_LAYOUT_GENERAL;
            case TextureLayout::eColorAttachmentOptimal:
                return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            case TextureLayout::eDepthAttachmentOptimal:
                return VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
            case TextureLayout::eShaderReadOnlyOptimal:
                return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            case TextureLayout::eTransferSrcOptimal:
                return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            case TextureLayout::eTransferDstOptimal:
                return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            case TextureLayout::ePresentSrc:
                return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            case TextureLayout::eUndefined:
            default:
                return VK_IMAGE_LAYOUT_UNDEFINED;
        }
    }

    inline VkPipelineStageFlags2KHR BuildPipelineStage(const PipelineStage stage)
    {
        VkPipelineStageFlags2KHR flags = 0;
        if ((stage & PipelineStage::eTopOfPipe) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT_KHR;
        if ((stage & PipelineStage::eBottomOfPipe) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT_KHR;
        if ((stage & PipelineStage::eAllCommands) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT_KHR;
        if ((stage & PipelineStage::eColorAttachmentOutput) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR;
        if ((stage & PipelineStage::eCopy) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_COPY_BIT_KHR;
        if ((stage & PipelineStage::eTransfer) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
        if ((stage & PipelineStage::eUndefined) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT_KHR;
        if ((stage & PipelineStage::eCompute) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT_KHR;
        if ((stage & PipelineStage::eFragment) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR;
        if ((stage & PipelineStage::eEarlyFragmentTests) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT_KHR;
        if ((stage & PipelineStage::eLateFragmentTests) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT_KHR;
        if ((stage & PipelineStage::eAccelerationStructureBuild) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
        if ((stage & PipelineStage::eIndirectDraw) != PipelineStage{})
            flags |= VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT_KHR;

        return flags;
    }

    inline VkAccessFlags2KHR ConvertAccessMask(const AccessMask mask)
    {
        VkAccessFlags2KHR flags = 0;
        if ((mask & AccessMask::eNone) != AccessMask{})
            flags |= VK_ACCESS_2_NONE;
        if ((mask & AccessMask::eColorAttachmentRead) != AccessMask{})
            flags |= VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT_KHR;
        if ((mask & AccessMask::eColorAttachmentWrite) != AccessMask{})
            flags |= VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT_KHR;
        if ((mask & AccessMask::eDepthAttachmentRead) != AccessMask{})
            flags |= VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
        if ((mask & AccessMask::eDepthAttachmentWrite) != AccessMask{})
            flags |= VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        if ((mask & AccessMask::eTransferRead) != AccessMask{})
            flags |= VK_ACCESS_2_TRANSFER_READ_BIT_KHR;
        if ((mask & AccessMask::eTransferWrite) != AccessMask{})
            flags |= VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR;
        if ((mask & AccessMask::eShaderStorageWrite) != AccessMask{})
            flags |= VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        if ((mask & AccessMask::eShaderRead) != AccessMask{})
            flags |= VK_ACCESS_2_SHADER_READ_BIT_KHR;
        if ((mask & AccessMask::eShaderWrite) != AccessMask{})
            flags |= VK_ACCESS_2_SHADER_WRITE_BIT_KHR;
        if ((mask & AccessMask::eAccelerationStructureRead) != AccessMask{})
            flags |= VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR;
        if ((mask & AccessMask::eAccelerationStructureWrite) != AccessMask{})
            flags |= VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
        if ((mask & AccessMask::eIndirectCommandRead) != AccessMask{})
            flags |= VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;

        return flags;
    }

    inline VkImageUsageFlags BuildTextureUsage(const TextureUsage usage)
    {
        VkImageUsageFlags flags = 0;
        if ((usage & TextureUsage::eTransferSrc) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        if ((usage & TextureUsage::eTransferDst) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        if ((usage & TextureUsage::eSampled) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_SAMPLED_BIT;
        if ((usage & TextureUsage::eColorAttachment) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        if ((usage & TextureUsage::eStorage) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_STORAGE_BIT;
        if ((usage & TextureUsage::eDepthAttachment) != TextureUsage{})
            flags |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        return flags;
    }

    inline VkShaderStageFlags BuildShaderStage(const ShaderStage stage)
    {
        VkShaderStageFlags flags = 0;

        if ((stage & ShaderStage::eVertex) != ShaderStage{})
            flags |= VK_SHADER_STAGE_VERTEX_BIT;
        if ((stage & ShaderStage::eFragment) != ShaderStage{})
            flags |= VK_SHADER_STAGE_FRAGMENT_BIT;
        if ((stage & ShaderStage::eCompute) != ShaderStage{})
            flags |= VK_SHADER_STAGE_COMPUTE_BIT;
        if ((stage & ShaderStage::eMesh) != ShaderStage{})
            flags |= VK_SHADER_STAGE_MESH_BIT_EXT;
        if ((stage & ShaderStage::eTask) != ShaderStage{})
            flags |= VK_SHADER_STAGE_TASK_BIT_EXT;
        if ((stage & ShaderStage::eUndefined) != ShaderStage{})
            flags |= VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;

        return flags;
    }

    // inline VmaMemoryUsage ConvertMemoryUsage(const MemoryUsage memUsage)
    //{
    //	switch (memUsage)
    //	{
    //	case MemoryUsage::eCpu:
    //		return VMA_MEMORY_USAGE_CPU_ONLY;
    //	case MemoryUsage::eGpu:
    //		return VMA_MEMORY_USAGE_GPU_ONLY;
    //	case MemoryUsage::eCpuToGpu:
    //		return VMA_MEMORY_USAGE_CPU_TO_GPU;
    //	default:
    //		return VMA_MEMORY_USAGE_UNKNOWN;
    //	}
    // }

    inline VkBufferUsageFlags BuildBufferUsage(const BufferUsage usage)
    {
        VkBufferUsageFlags flags = 0;
        if ((usage & BufferUsage::eVertexBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        if ((usage & BufferUsage::eIndexBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
        if ((usage & BufferUsage::eUniformBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
        if ((usage & BufferUsage::eStorageBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
        if ((usage & BufferUsage::eTransferSrc) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
        if ((usage & BufferUsage::eTransferDst) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        if ((usage & BufferUsage::eResourceDescriptorBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT;
        if ((usage & BufferUsage::eSamplerDescriptorBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT;
        if ((usage & BufferUsage::eShaderDeviceAddress) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_EXT;
        if ((usage & BufferUsage::eAccelerationStructureStorageBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR;
        if ((usage & BufferUsage::eAccelerationStructureBuildInputReadOnly) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR;
        if ((usage & BufferUsage::eIndirectBuffer) != BufferUsage{})
            flags |= VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;

        return flags;
    }

    inline VkDescriptorType ConvertDescriptorType(const DescriptorType type)
    {
        switch (type)
        {
            case DescriptorType::eStorageBuffer:
                return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
            case DescriptorType::eUniformBuffer:
                return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            case DescriptorType::eStorageTexture:
                return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
            case DescriptorType::eSampledImage:
                return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            case DescriptorType::eSamplerState:
                return VK_DESCRIPTOR_TYPE_SAMPLER;
            case DescriptorType::eTextureSampler:
                return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            case DescriptorType::eAccelerationStructure:
                return VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR;
            case DescriptorType::eUndefined:
            default:
                return VK_DESCRIPTOR_TYPE_MAX_ENUM;
        }
    }

    inline VkFilter ConvertFilter(const TextureFilter filter)
    {
        switch (filter)
        {
            case TextureFilter::eLinear:
                return VK_FILTER_LINEAR;
            case TextureFilter::eNearest:
                return VK_FILTER_NEAREST;
            default:
                return VK_FILTER_MAX_ENUM;
        }
    }

    inline VkSamplerMipmapMode ConvertMipmapMode(const TextureFilter filter)
    {
        switch (filter)
        {
            case TextureFilter::eLinear:
                return VK_SAMPLER_MIPMAP_MODE_LINEAR;
            case TextureFilter::eNearest:
                return VK_SAMPLER_MIPMAP_MODE_NEAREST;
            default:
                return VK_SAMPLER_MIPMAP_MODE_MAX_ENUM;
        }
    }

    inline VkSamplerAddressMode ConvertWrapMode(const TextureWrapMode mode)
    {
        switch (mode)
        {
            case TextureWrapMode::eRepeat:
                return VK_SAMPLER_ADDRESS_MODE_REPEAT;
            case TextureWrapMode::eMirroredRepeat:
                return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
            case TextureWrapMode::eClampToEdge:
                return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
            default:
                return VK_SAMPLER_ADDRESS_MODE_MAX_ENUM;
        }
    }

    inline VkIndexType ConvertIndexType(const IndexType type)
    {
        switch (type)
        {
            case IndexType::eUint16:
                return VK_INDEX_TYPE_UINT16;
            default:
            case IndexType::eUint32:
                return VK_INDEX_TYPE_UINT32;
        }
    }

    inline VkAccelerationStructureTypeKHR ConvertAccelerationStructureType(const AccelerationStructureType type)
    {
        switch (type)
        {
            case AccelerationStructureType::eBottomLevel: return VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
            case AccelerationStructureType::eTopLevel:    return VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
        }

        return VK_ACCELERATION_STRUCTURE_TYPE_MAX_ENUM_KHR;
    }

    inline bool IsDepthFormat(const Format format)
    {
        return format == Format::eD32Sfloat;
    }

    inline VkImageSubresourceRange GetFullSubresourceRange(const Format format)
    {
        VkImageSubresourceRange range{};
        range.aspectMask = IsDepthFormat(format) ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
        range.baseMipLevel = 0;
        range.levelCount = VK_REMAINING_MIP_LEVELS;
        range.baseArrayLayer = 0;
        range.layerCount = VK_REMAINING_ARRAY_LAYERS;

        return range;
    }
}
