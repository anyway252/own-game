#include "Engine/log.hpp"
#include <Engine/engine.hpp>

int main()
{
    Engine::Engine engine;
    
    engine.Initialize();
    engine.Shutdown();

    return 0;
}