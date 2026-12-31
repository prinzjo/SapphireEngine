#pragma once

#include <Core/Log.h>
#include <Core/Assert.h>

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
}