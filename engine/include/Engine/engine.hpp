#pragma once
#include <iostream>
#include <Engine/error.hpp>
#include <Engine/window.hpp>
#include <Engine/event.hpp>
#include <optional>

namespace Engine
{
    class Engine
    {
        public:
            Result<void> Initialize();
            void Shutdown();
            bool ShouldClose()const;
            void PollEvent();
            std::optional<Event> TryPopEvent();
            Result<void> SetCursorMode(CursorMode mode);
        private:
            Window m_window;
    };
}