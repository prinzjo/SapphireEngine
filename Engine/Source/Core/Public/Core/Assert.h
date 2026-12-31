#pragma once

#include <csignal>
#include <cstdlib>
#include <source_location>
#include <string_view>

namespace Sapphire
{
    void AssertFailed(std::string_view expression, std::source_location location, std::string_view msg = {});
}

#ifdef _MSC_VER
    #define SAPPHIRE_DEBUG_BREAK __debugbreak()
#else
    #define SAPPHIRE_DEBUG_BREAK std::raise(SIGTRAP)
#endif

#ifdef SAPPHIRE_ENABLE_ASSERTS

    #define SAPPHIRE_ASSERT(condition, ...) \
        do \
        { \
            if (!(condition)) \
            { \
                Sapphire::AssertFailed(#condition, std::source_location::current() __VA_OPT__(, ) __VA_ARGS__); \
                SAPPHIRE_DEBUG_BREAK; \
                std::abort(); \
            } \
        } while (false)

#else
    #define SAPPHIRE_ASSERT(condition, ...) ((void)0)
#endif