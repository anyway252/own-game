#include <gtest/gtest.h>
#include <Engine/application.hpp>

TEST(ApplicationTest, Initialize)
{
    Engine::Application app;

    auto result = app.Initialize();

    EXPECT_TRUE(result.has_value());
}

TEST(ApplicationTest, InitializeTwice)
{
    Engine::Application app;

    ASSERT_TRUE(app.Initialize());

    auto result = app.Initialize();

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::InvalidArgument
    );
}

TEST(ApplicationTest, ReinitializeAfterShutdown)
{
    Engine::Application app;

    ASSERT_TRUE(app.Initialize());

    app.Shutdown();

    auto result = app.Initialize();

    EXPECT_TRUE(result.has_value());

    app.Shutdown();
}