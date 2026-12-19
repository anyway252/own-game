#include "Engine/error.hpp"
#include <Engine/application.hpp>
#include <Engine/engine.hpp>
#include <chrono>
#include <thread>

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

            std:std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }

        return {};
    }
}