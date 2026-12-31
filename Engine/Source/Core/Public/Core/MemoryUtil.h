#pragma once

#include "Assert.h"
#include "Types.h"

#include <bit>

namespace Sapphire
{
    inline U64 MemAlign(const U64 value, const U64 alignment)
    {
        SAPPHIRE_ASSERT(std::has_single_bit(alignment), "Alignment must be a power of two");
        return (value + alignment - 1) & ~(alignment - 1);
    }
}
