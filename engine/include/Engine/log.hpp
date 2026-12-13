#pragma once

#include <utility>
#include <string_view>
#include <spdlog/fmt/fmt.h>

namespace Engine 
{
    class Log
    {
        public:
            static void Init();

            static void Info(std::string_view message);
            static void Warn(std::string_view message);
            static void Error(std::string_view message);

            template<typename ...Args>
            static void Info(fmt::format_string<Args...> format,Args&&... args)
            {
                Info(fmt::format(format,std::forward<Args>(args)...));
            }

            template<typename ...Args>
            static void Warn(fmt::format_string<Args...> format,Args&&... args)
            {
                Warn(fmt::format(format,std::forward<Args>(args)...));
            }

            template<typename ...Args>
            static void Error(fmt::format_string<Args...> format,Args&&... args)
            {
                Error(fmt::format(format,std::forward<Args>(args)...));
            }
    };
}

//Logging macros

#define ENGINE_INFO(...) Engine::Log::Info(__VA_ARGS__)
#define ENGINE_WARN(...) Engine::Log::Warn(__VA_ARGS__)
#define ENGINE_ERROR(...) Engine::Log::Error(__VA_ARGS__)
