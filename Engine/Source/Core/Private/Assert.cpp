#include "Core/Assert.h"

#include <format>

#include "Core/Log.h"

namespace Sapphire
{
    void AssertFailed(const std::string_view expression, const std::source_location location, const std::string_view msg)
    {
        std::string logmsg = std::format(
            "Assertion failed: {}\n"
            "Message: {}\n"
            "File: {}:{}\n"
            "Function: {}\n",
            expression,
            msg,
            location.file_name(),
            location.line(),
            location.function_name());

        Log::LogMsg(logmsg, location, LogLevel::eError);
    }
}
