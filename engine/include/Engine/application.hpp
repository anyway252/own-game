#pragma once
#include "timer.hpp"
#include <Engine/engine.hpp>
#include <Engine/log.hpp>
#include <Engine/input.hpp>
#include <Engine/timer.hpp>
#include <cstdint>

namespace Engine
{
    struct RunConfig
    {
        std::uint32_t targetFPS{60};
    };

    class Application
    {
        public:
            virtual ~Application() = default;
            Result<void> Initialize();
            Result<void> Run(RunConfig config = {});
            void Shutdown();
            void processEvent();
            Result<void> SetCursorMode(CursorMode mode);

            void RequestExit()noexcept;

        protected:
            virtual void OnUpdate(double deltaTime);
            virtual void OnRender();

            const Input& GetInput()const
            {
                return m_input;
            }
            
        private:

            bool ShouldExit()const;
            bool m_exitRequested{false};
            Engine m_engine;
            bool m_initialized{false};
            Input m_input;
            Timer m_timer;
    };
}