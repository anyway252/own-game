#pragma once
#include <Engine/engine.hpp>
#include <Engine/log.hpp>
#include <Engine/input.hpp>

namespace Engine
{
    class Application
    {
        public:
            Result<void> Initialize();
            Result<void> Run();
            void Shutdown();
            void processEvent(); 
        private:
            Engine m_engine;
            bool m_initialized{false};
            Input m_input;
    };
}