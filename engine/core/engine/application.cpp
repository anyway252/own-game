#include "Engine/error.hpp"
#include "Engine/event.hpp"
#include "Engine/log.hpp"
#include <Engine/application.hpp>
#include <Engine/engine.hpp>
#include <chrono>
#include <thread>
#include <variant>

namespace Engine 
{
    Result<void> Application::Initialize()
    {
        if(m_initialized)
        {
            return std::unexpected(
                Error(
                    ErrorCode::InvalidArgument,
                    "Application is already initialized"
                )
            );
        }

        auto result = m_engine.Initialize();

        if(!result)
        {
            return std::unexpected(result.error());
        }

        m_initialized = true;

        return {};
    }

    void Application::Shutdown()
    {
        if(!m_initialized)
            return ;

        m_engine.Shutdown();

        m_initialized = false;   
    }

    Result<void> Application::Run()
    {
        if(!m_initialized)
        {
            return std::unexpected(Error(
                ErrorCode::InvalidArgument,
                "application not initialized"
            ));
        }

        while(!m_engine.ShouldClose())
        {
            m_engine.PollEvent();

            processEvent();

            std:std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }

        return {};
    }

    void Application::processEvent()
    {
        while(auto event = m_engine.TryPopEvent())
        {
            if(auto* resize = std::get_if<FramebufferResizeEvent>(&*event))
            {
                Log::Info("Framebuffer resize {} x {} ",resize->width,resize->height);
            }
            else if(std::holds_alternative<WindowCloseEvent>(*event))
            {
                Log::Info("Window close requested");
            }

        }
    }
}