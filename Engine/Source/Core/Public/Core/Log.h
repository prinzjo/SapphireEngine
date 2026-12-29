#pragma once

#include <format>
#include <source_location>
#include <string_view>
#include <utility>

namespace Sapphire
{
    enum class LogLevel
    {
        eInfo,
        eWarn,
        eError,
        eCritical,
    };

    class Log
    {
    public:
        Log();
        ~Log();

        Log(const Log&) = delete;
        Log& operator=(const Log&) = delete;

        static void LogMsg(std::string_view msg, std::source_location location, LogLevel level);

        template<typename... Args>
        static void LogMsg(std::source_location location, LogLevel level, std::format_string<Args...> fmt, Args&&... args)
        {
            LogMsg(std::format(fmt, std::forward<Args>(args)...), location, level);
        }

    private:
        static void Initialize();
        static void Shutdown();
    };

    #define SAPPHIRE_INFO(...) Sapphire::Log::LogMsg(std::source_location::current(), Sapphire::LogLevel::eInfo, __VA_ARGS__)
    #define SAPPHIRE_WARN(...) Sapphire::Log::LogMsg(std::source_location::current(), Sapphire::LogLevel::eWarn, __VA_ARGS__)
    #define SAPPHIRE_ERROR(...) Sapphire::Log::LogMsg(std::source_location::current(), Sapphire::LogLevel::eError, __VA_ARGS__)
    #define SAPPHIRE_CRITICAL(...) Sapphire::Log::LogMsg(std::source_location::current(), Sapphire::LogLevel::eCritical, __VA_ARGS__)
}
