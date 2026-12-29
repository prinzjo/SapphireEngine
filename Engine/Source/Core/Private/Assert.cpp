#include "Core/Assert.h"

#include <cstdio>

namespace Sapphire
{
    void AssertFailed(const std::string_view expression, const std::source_location location, const std::string_view msg)
    {
        std::fprintf(stderr,
            "Assertion failed: %.*s\n"
            "Message: %.*s\n"
            "File: %s:%u\n"
            "Function: %s\n",
            static_cast<int>(expression.size()),
            expression.data(),
            static_cast<int>(msg.size()),
            msg.empty() ? "" : msg.data(),
            location.file_name(),
            location.line(),
            location.function_name());

        std::fflush(stderr);
    }
}
