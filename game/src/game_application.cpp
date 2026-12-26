#include "game_application.hpp"
#include "Engine/event.hpp"
#include <Engine/log.hpp>


namespace Game
{
    void GameApplication::OnUpdate(double deltaTime)
    {
        constexpr double speed = 5.0;

        if(GetInput().IsKeyDown(Engine::KeyCode::W))
        {
            m_position += speed * deltaTime;
        }

        if(GetInput().IsKeyReleased(Engine::KeyCode::W))
        {
            Engine::Log::Info("m_position {}",m_position);
        }
        if (GetInput().IsKeyPressed(Engine::KeyCode::Escape))
        {
            RequestExit();
            return;
        }
    }

    void GameApplication::OnRender()
    {

    }
}