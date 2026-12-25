#include <gtest/gtest.h>
#include <Engine/timer.hpp>
#include <thread>
#include <chrono>

TEST(TimerTest, Initialization)
{
    Engine::Timer timer;

    EXPECT_DOUBLE_EQ(timer.DeltaSeconds(), 0.0);
    EXPECT_DOUBLE_EQ(timer.ElapsedSeconds(), 0.0);
}

TEST(TimerTest, Tick)
{
    Engine::Timer timer;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(10)
    );

    timer.Tick();

    EXPECT_GT(timer.DeltaSeconds(), 0.0);
    EXPECT_DOUBLE_EQ(
        timer.DeltaSeconds(),
        timer.ElapsedSeconds()
    );
}
TEST(TimerTest, Accumulation)
{
    Engine::Timer timer;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(10)
    );
    timer.Tick();

    double firstDelta = timer.DeltaSeconds();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(10)
    );
    timer.Tick();

    double secondDelta = timer.DeltaSeconds();

    EXPECT_NEAR(
        timer.ElapsedSeconds(),
        firstDelta + secondDelta,
        1e-9
    );
}

TEST(TimerTest, Reset)
{
    Engine::Timer timer;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(10)
    );
    timer.Tick();

    timer.Reset();

    EXPECT_DOUBLE_EQ(timer.DeltaSeconds(), 0.0);
    EXPECT_DOUBLE_EQ(timer.ElapsedSeconds(), 0.0);
}