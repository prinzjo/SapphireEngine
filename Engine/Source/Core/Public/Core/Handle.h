#pragma once
#include "Types.h"

namespace Sapphire
{
    template<typename Tag>
    struct Handle
    {
        U32 index = 0;
        U32 generation = 0;

        explicit operator bool() const { return generation != 0; }
        bool operator==(const Handle&) const = default;
    };
}
