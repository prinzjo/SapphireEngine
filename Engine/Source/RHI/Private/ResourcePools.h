#pragma once

#include "RHI/Common.h"
#include "RHI/Texture.h"
#include "Core/Pool.h"

#include <volk.h>

namespace Sapphire
{
    struct Texture
    {
        VkImage image{};
        VkImageView view{};
        VkExtent3D extent{};
        Format format = Format::eUndefined;
    };

    struct ResourcePools
    {
        Pool<Texture, TextureTag> textures;
    };
}
