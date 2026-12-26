#pragma once
#include <Engine/application.hpp>

namespace Game
{
    class GameApplication final : public Engine::Application
    {
        protected:
            void OnUpdate(double deltaTime) override;
            void OnRender() override;

        private:
            double m_position{0.0};
    };
}
