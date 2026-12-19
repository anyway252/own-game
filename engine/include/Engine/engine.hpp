#pragma once
#include <iostream>
#include <Engine/error.hpp>
#include <Engine/window.hpp>
namespace Engine
{
    class Engine
    {
        public:
            Result<void> Initialize();
            void Shutdown();
            bool ShouldClose()const;
            void PollEvent();
        private:
            Window m_window;
    };
}