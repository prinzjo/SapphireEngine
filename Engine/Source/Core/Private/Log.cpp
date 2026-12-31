#include <filesystem>
#include <iostream>
#include <Core/Log.h>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <memory>

#include "Core/Assert.h"

namespace Sapphire
{
    static std::shared_ptr<spdlog::logger> s_Logger;

    Log::Log()
    {
        Initialize();
    }

    Log::~Log()
    {
        Shutdown();
    }

    void Log::LogMsg(std::string_view msg, std::source_location location, LogLevel level)
    {
        const std::string file = std::filesystem::path(location.file_name()).filename().string();
        const std::string formatted = std::format("{} ({}:{})", msg, file, location.line());

        if (s_Logger == nullptr)
        {
            std::cerr << "Sapphire: " << formatted << std::endl;
            return;
        }

        switch (level)
        {
            case LogLevel::eInfo:
                s_Logger->info(formatted);
                break;
            case LogLevel::eWarn:
                s_Logger->warn(formatted);
                break;
            case LogLevel::eError:
                s_Logger->error(formatted);
                break;
            case LogLevel::eCritical:
                s_Logger->critical(formatted);
                break;
        }
    }

    void Log::Initialize()
    {
        SAPPHIRE_ASSERT(s_Logger == nullptr, "Attempted to initialize logger twice!");

        std::vector<spdlog::sink_ptr> logSinks = {
            std::make_shared<spdlog::sinks::basic_file_sink_mt>("Sapphire.log", true),
            std::make_shared<spdlog::sinks::stdout_color_sink_mt>(),
        };

        logSinks[0]->set_pattern("[%T] [%l] %n: %v");
        logSinks[1]->set_pattern("[%T] [%l] %n: %v");

        s_Logger = std::make_shared<spdlog::logger>("Sapphire", begin(logSinks), end(logSinks));
        spdlog::register_logger(s_Logger);
        s_Logger->set_level(spdlog::level::info);
        s_Logger->flush_on(spdlog::level::info);
    }

    void Log::Shutdown()
    {
        spdlog::shutdown();
        s_Logger = nullptr;
    }
}
