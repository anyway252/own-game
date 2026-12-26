#include "Engine/error.hpp"
#include "Engine/event.hpp"
#include "Engine/log.hpp"
#include <Engine/application.hpp>
#include <Engine/engine.hpp>
#include <chrono>
#include <ctime>
#include <thread>
#include <variant>
#include <algorithm>

namespace Engine 
{

    void Application::OnUpdate(double){}
    void Application::OnRender(){}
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
        m_exitRequested =false;

        return {};
    }

    void Application::Shutdown()
    {
        if(!m_initialized)
            return ;

        m_engine.Shutdown();

        m_input.Reset();

        m_initialized = false;   
    }

    Result<void> Application::Run(RunConfig config)
    {
        if(!m_initialized)
        {
            return std::unexpected(Error(
                ErrorCode::InvalidArgument,
                "application not initialized"
            ));
        }
        m_timer.Reset();
        constexpr double MaxFrameDelta = 0.1;

        using Clock = std::chrono::steady_clock;

        Clock::duration frameDuration{};

        if (config.targetFPS > 0)
        {
        frameDuration =std::chrono::duration_cast<Clock::duration>(
            std::chrono::duration<double>(1.0 / config.targetFPS)
        );
        }





        while(!ShouldExit())
        {
            auto frameStart = Clock::now();

            m_timer.Tick();

            m_input.BeginFrame();

            m_engine.PollEvent();

            processEvent();

            if(m_engine.ShouldClose())
                break;


            double deltaTime = std::min(m_timer.DeltaSeconds(),MaxFrameDelta);

            OnUpdate(deltaTime);
            
            if(ShouldExit())
                break;

            OnRender();

            if(ShouldExit())
                break;
            if(config.targetFPS > 0)
                std::this_thread::sleep_until(frameStart + frameDuration);
        }

        return {};
    }
    Result<void> Application::SetCursorMode(CursorMode mode)
    {
        auto result = m_engine.SetCursorMode(mode);
        if(!result)
            return result;

        m_input.ResetMouseTracking();

        return {};
    }

    void Application::processEvent()
    {
        while(auto event = m_engine.TryPopEvent())
        {
            m_input.OnEvent(*event);

            if(auto* resize = std::get_if<FramebufferResizeEvent>(&*event))
            {
                Log::Info("Framebuffer resize {} x {} ",resize->width,resize->height);
            }
            else if(std::holds_alternative<WindowCloseEvent>(*event))
            {
                Log::Info("Window close requested");
            }
            else if(auto* pressed = std::get_if<KeyPressEvent>(&*event))
            {
                Log::Info("Key Pressed {}",static_cast<int>(pressed->key));
            }
            else if(auto* released = std::get_if<KeyReleaseEvent>(&*event))
            {
                Log::Info("Key released {}",static_cast<int>(released->key));
            }
            else if(auto* repeated = std::get_if<KeyRepeatedEvent>(&*event))
            {
                Log::Info("Key repeated {}",static_cast<int>(repeated->key));
            }
        }
    }

    void Application::RequestExit()noexcept
    {
        m_exitRequested = true;
    }
    bool Application::ShouldExit()const
    {
        return m_exitRequested || m_engine.ShouldClose();
    }
}