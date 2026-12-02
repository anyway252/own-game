
#include <gtest/gtest.h>

#include <Engine/engine.hpp>

#include <iostream>
#include <sstream>
#include <string>

TEST(EngineTest, LifecycleMessages)
{
    std::ostringstream output;

    // Redirect std::cout
    std::streambuf* oldBuffer =
        std::cout.rdbuf(output.rdbuf());

    Engine::Engine engine;

    engine.Initialize();
    engine.Shutdown();

    // Restore std::cout
    std::cout.rdbuf(oldBuffer);

    EXPECT_EQ(
        output.str(),
        "Engine Initialized!\nEngine shutdown!\n"
    );
}
