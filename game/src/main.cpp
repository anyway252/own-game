#include "Engine/log.hpp"
#include <Engine/engine.hpp>
#include <Engine/application.hpp>
#include <iostream>
#include "game_application.hpp"

int main()
{
    Engine::Log::Init();

    Game::GameApplication app;

    auto result = app.Initialize();

    if(!result)
    {
        std::cerr<<result.error().message<<"\n";

        return 1;
    }

    auto runResult = app.Run();

    app.Shutdown();

    if(!runResult)
    {
        std::cerr<<runResult.error().message<<"\n";
        return 1;
    }

    return 0;
}