
#include <gtest/gtest.h>

#include <Engine/engine.hpp>
#include <Engine/assert.hpp>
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

    auto result = engine.Initialize();
    ASSERT_TRUE(result.has_value());
    engine.Shutdown();

    // Restore std::cout
    std::cout.rdbuf(oldBuffer);

    EXPECT_EQ(
        output.str(),
        "Engine initialized!\nEngine shutdown!\n"
    );
}

TEST(AssertTest,conditionIsTure)
{
    int value = 10;

    ENGINE_ASSERT(value > 0, "value must be positive");
}
#ifndef NDEBUG

    TEST(AssertTest,conditionIsFalse)
    {
        EXPECT_DEATH(ENGINE_ASSERT(false, "This should fail"),".*");
    }
#endif