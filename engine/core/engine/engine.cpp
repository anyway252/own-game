#include "Engine/event.hpp"
#include "Engine/window.hpp"
#include <Engine/engine.hpp>

namespace Engine 
{
    Result<void> Engine::Initialize()
    {
        WindowConfig config;

        auto result = m_window.Initialize(config);

        if(!result)
            return result;

        std::cout<<"Engine initialized!\n";

        return {};
    }

    void Engine::Shutdown()
    {
        m_window.Shutdown();

        std::cout<<"Engine shutdown!\n";
    }
    bool Engine::ShouldClose()const
    {
        return m_window.ShouldClose();
    }

    void Engine::PollEvent()
    {
        m_window.PollEvent();
    }

    std::optional<Event> Engine::TryPopEvent()
    {
        return m_window.TryPopEvent();
    }
    Result<void> Engine::SetCursorMode(CursorMode mode)
    {
        return m_window.SetCursorMode(mode);
    }
}

