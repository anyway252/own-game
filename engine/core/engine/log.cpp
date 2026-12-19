#include <Engine/log.hpp>
#include <spdlog/spdlog.h>

namespace Engine
{
    void Log::Init()
    {
        spdlog::set_pattern("[%T] [%^%l%$] %v");   
    }

    void Log::Info(std::string_view message)
    {
        spdlog::info("{}",message);
    }
    void Log::Warn(std::string_view message)
    {
        spdlog::warn("{}",message);
    }
    void Log::Error(std::string_view message)
    {
        spdlog::error("{}",message);
    }
}
