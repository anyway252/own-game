#pragma once
#include <Engine/engine.hpp>

namespace Engine
{
    class Application
    {
        public:
            Result<void> Initialize();
            Result<void> Run();
            void Shutdown();
        
        private:
            Engine m_engine;
            bool m_initialized{false};
    };
}