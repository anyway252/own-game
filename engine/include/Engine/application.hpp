#pragma once
#include "timer.hpp"
#include <Engine/engine.hpp>
#include <Engine/log.hpp>
#include <Engine/input.hpp>
#include <Engine/timer.hpp>

namespace Engine
{
    class Application
    {
        public:
            virtual ~Application() = default;
            Result<void> Initialize();
            Result<void> Run();
            void Shutdown();
            void processEvent();
            Result<void> SetCursorMode(CursorMode mode);

        protected:
            virtual void OnUpdate(double deltaTime);
            virtual void OnRender();
            
        private:
            Engine m_engine;
            bool m_initialized{false};
            Input m_input;
            Timer m_timer;
    };
}