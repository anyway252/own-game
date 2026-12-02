#include <Engine/log.hpp>
#include <gtest/gtest.h>

TEST(LogTest,ConsoleOutput)
{
    Engine::Log::Init();
    
    int hp = 100;
    float x = 10.5f;
    float y = 20.5f;

    ENGINE_INFO("engine initialzied");
    ENGINE_INFO("player hp {}",hp);
    ENGINE_INFO("player position x{},y{}",x,y);
    ENGINE_WARN("This is a Warning.");
    ENGINE_ERROR("This is a error.");

    SUCCEED();
}