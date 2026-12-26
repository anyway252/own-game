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

TEST(ApplicationTest, RunWithoutInitialization)
{
    Engine::Application app;

    auto result = app.Run();

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::InvalidArgument
    );
}
namespace
{
    class TestApplication : public Engine::Application
    {
    public:
        int updateCount{0};
        int renderCount{0};
        double lastDeltaTime{0.0};

    protected:
        void OnUpdate(double deltaTime) override
        {
            ++updateCount;
            lastDeltaTime = deltaTime;

            if (updateCount == 3)
                RequestExit();
        }

        void OnRender() override
        {
            ++renderCount;
        }
    };
}
TEST(ApplicationTest, GameLoop)
{
    TestApplication app;

    ASSERT_TRUE(app.Initialize());

    auto result = app.Run({.targetFPS = 0});

    app.Shutdown();

    EXPECT_TRUE(result.has_value());

    EXPECT_EQ(app.updateCount, 3);
    EXPECT_EQ(app.renderCount, 2);

    EXPECT_GE(app.lastDeltaTime, 0.0);
    EXPECT_LE(app.lastDeltaTime, 0.1);
}